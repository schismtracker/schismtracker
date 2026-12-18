/*
 * Schism Tracker - a cross-platform Impulse Tracker clone
 * copyright (c) 2003-2005 Storlek <storlek@rigelseven.com>
 * copyright (c) 2005-2008 Mrs. Brisby <mrs.brisby@nimh.org>
 * copyright (c) 2009 Storlek & Mrs. Brisby
 * copyright (c) 2010-2012 Storlek
 * URL: http://schismtracker.org/
 *
 * This program is free software; you can redistribute it and/or modify
 * it under the terms of the GNU General Public License as published by
 * the Free Software Foundation; either version 2 of the License, or
 * (at your option) any later version.
 *
 * This program is distributed in the hope that it will be useful,
 * but WITHOUT ANY WARRANTY; without even the implied warranty of
 * MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
 * GNU General Public License for more details.
 *
 * You should have received a copy of the GNU General Public License
 * along with this program; if not, write to the Free Software
 * Foundation, Inc., 59 Temple Place, Suite 330, Boston, MA  02111-1307  USA
 */

#include "headers.h"
#include "mem.h"
#include "backend/mt.h"

#include "init.h"

#ifdef SCHISM_WIN32
# include <windows.h>
#endif

#ifdef SCHISM_WII
# define RECURSIVE_MUTEX_HACK 1
#endif

#ifdef RECURSIVE_MUTEX_HACK
# include "atomic.h"
#endif

/* ------------------------------------ */

#ifdef SDL_PASSED_BEGINTHREAD_ENDTHREAD
static SDL_Thread *(SDLCALL *sdl12_CreateThread)(int (SDLCALL *fn)(void *), void *data, pfnSDL_CurrentBeginThread begin pfnSDL_CurrentEndThread);
#else
static SDL_Thread *(SDLCALL *sdl12_CreateThread)(int (SDLCALL *fn)(void *), void *data);
#endif
static void (SDLCALL *sdl12_WaitThread)(SDL_Thread *thread, int *status);
static uint32_t (SDLCALL *sdl12_ThreadID)(void);

struct mt_thread {
	SDL_Thread *thread;

	schism_thread_function_t func;
	void *userdata;
};

static int sdl12_dummy_thread_func(void *userdata)
{
	mt_thread_t *thread = userdata;

	return thread->func(thread->userdata);
}

static mt_thread_t *sdl12_thread_create(schism_thread_function_t func, SCHISM_UNUSED const char *name, void *userdata)
{
	mt_thread_t *thread = mem_alloc(sizeof(*thread));

	thread->func = func;
	thread->userdata = userdata;

	/* ew */
	SDL_Thread *sdl_thread = sdl12_CreateThread(sdl12_dummy_thread_func, thread
#ifdef SDL_PASSED_BEGINTHREAD_ENDTHREAD
		,
# ifdef __OS2__
		_beginthread, _endthread
# elif defined(_WIN32_WCE)
		NULL, NULL,
# else
		_beginthreadex, _endthreadex
# endif
#endif
	);
	if (!sdl_thread) {
		free(thread);
		return NULL;
	}

	thread->thread = sdl_thread;

	return thread;
}

static void sdl12_thread_wait(mt_thread_t *thread, int *status)
{
	sdl12_WaitThread(thread->thread, status);

	free(thread);
}

static void sdl12_thread_set_priority(SCHISM_UNUSED int priority)
{
#ifdef SCHISM_WIN32
	// equivalent to what SDL 2 does
	int npri;

	switch (priority) {
#define PRIORITY(x, y) case MT_THREAD_PRIORITY_##x: npri = THREAD_PRIORITY_##y; break 
	PRIORITY(LOW, LOWEST);
	PRIORITY(NORMAL, NORMAL);
	PRIORITY(HIGH, HIGHEST);
	PRIORITY(TIME_CRITICAL, TIME_CRITICAL);
	default: return;
#undef PRIORITY
	}

	SetThreadPriority(GetCurrentThread(), npri);
#else
	/* no-op */
#endif
}

// returns the current thread's ID
static mt_thread_id_t sdl12_thread_id(void)
{
	return sdl12_ThreadID();
}

/* -------------------------------------------------------------- */
/* mutexes */

static SDL_mutex *(SDLCALL *sdl12_CreateMutex)(void);
static void (SDLCALL *sdl12_DestroyMutex)(SDL_mutex *mutex);
static int (SDLCALL *sdl12_mutexP)(SDL_mutex *mutex);
static int (SDLCALL *sdl12_mutexV)(SDL_mutex *mutex);

struct mt_mutex {
	SDL_mutex *mutex;

#ifdef RECURSIVE_MUTEX_HACK
	struct atm owner;
	size_t count;
#endif
};

static mt_mutex_t *sdl12_mutex_create(void)
{
	mt_mutex_t *mutex = mem_alloc(sizeof(*mutex));

	mutex->mutex = sdl12_CreateMutex();
	if (!mutex->mutex) {
		free(mutex);
		return NULL;
	}

	return mutex;
}

static void sdl12_mutex_delete(mt_mutex_t *mutex)
{
	sdl12_DestroyMutex(mutex->mutex);
	free(mutex);
}

static void sdl12_mutex_lock(mt_mutex_t *mutex)
{
#ifdef RECURSIVE_MUTEX_HACK
	mt_thread_id_t me = sdl12_thread_id();

	if (atm_load(&mutex->owner) == me) {
		mutex->count++;
		return;
	}

	sdl12_mutexP(mutex->mutex);

	atm_store(&mutex->owner, me);
	mutex->count = 1;
#else
	sdl12_mutexP(mutex->mutex);
#endif
}

static void sdl12_mutex_unlock(mt_mutex_t *mutex)
{
#ifdef RECURSIVE_MUTEX_HACK
	mt_thread_id_t me = sdl12_thread_id();

	SCHISM_RUNTIME_ASSERT(atm_load(&mutex->owner) == me,
		"can't unlock an unowned mutex");

	if (!--mutex->count) {
		/* Hopefully invalid thread ID */
		atm_store(&mutex->owner, -1);
		sdl12_mutexV(mutex->mutex);
	}
#else
	sdl12_mutexV(mutex->mutex);
#endif
}

/* -------------------------------------------------------------- */

static SDL_cond *(SDLCALL *sdl12_CreateCond)(void);
static void (SDLCALL *sdl12_DestroyCond)(SDL_cond *cond);
static int (SDLCALL *sdl12_CondSignal)(SDL_cond *cond);
static int (SDLCALL *sdl12_CondWait)(SDL_cond *cond, SDL_mutex *mut);
static int (SDLCALL *sdl12_CondWaitTimeout)(SDL_cond *cond, SDL_mutex *mut, uint32_t timeout);

struct mt_cond {
	SDL_cond *cond;
};

static mt_cond_t *sdl12_cond_create(void)
{
	mt_cond_t *cond = mem_alloc(sizeof(*cond));

	cond->cond = sdl12_CreateCond();
	if (!cond->cond) {
		free(cond);
		return NULL;
	}

	return cond;
}

static void sdl12_cond_delete(mt_cond_t *cond)
{
	sdl12_DestroyCond(cond->cond);
	free(cond);
}

static void sdl12_cond_signal(mt_cond_t *cond)
{
	sdl12_CondSignal(cond->cond);
}

static void sdl12_cond_wait(mt_cond_t *cond, mt_mutex_t *mutex)
{
	sdl12_CondWait(cond->cond, mutex->mutex);
}

static void sdl12_cond_wait_timeout(mt_cond_t *cond, mt_mutex_t *mutex, uint32_t timeout)
{
	sdl12_CondWaitTimeout(cond->cond, mutex->mutex, timeout);
}

//////////////////////////////////////////////////////////////////////////////

static SDL_sem *(SDLCALL *sdl12_CreateSemaphore)(Uint32 initial) = NULL;
static void (SDLCALL *sdl12_DestroySemaphore)(SDL_sem *sem) = NULL;
static int (SDLCALL *sdl12_SemPost)(SDL_sem *sem) = NULL;
static int (SDLCALL *sdl12_SemWait)(SDL_sem *sem) = NULL;
static int (SDLCALL *sdl12_SemWaitTimeout)(SDL_sem *sem, Uint32 timeout) = NULL;

struct mt_sem {
	SDL_sem *sem;
};

static mt_sem_t *sdl12_sem_create(void)
{
	mt_sem_t *sem = mem_alloc(sizeof(*sem));

	sem->sem = sdl12_CreateSemaphore(0);
	if (!sem->sem) {
		free(sem);
		return NULL;
	}

	return sem;
}

static void sdl12_sem_delete(mt_sem_t *sem)
{
	sdl12_DestroySemaphore(sem->sem);
	free(sem);
}

static void sdl12_sem_post(mt_sem_t *sem)
{
	sdl12_SemPost(sem->sem);
}

static void sdl12_sem_wait(mt_sem_t *sem)
{
	sdl12_SemWait(sem->sem);
}

static void sdl12_sem_wait_timeout(mt_sem_t *sem, uint32_t timeout)
{
	sdl12_SemWaitTimeout(sem->sem, timeout);
}

//////////////////////////////////////////////////////////////////////////////

static int sdl12_threads_load_syms(void)
{
	SCHISM_SDL12_SYM(CreateThread);
	SCHISM_SDL12_SYM(WaitThread);
	SCHISM_SDL12_SYM(ThreadID);

	SCHISM_SDL12_SYM(CreateMutex);
	SCHISM_SDL12_SYM(DestroyMutex);
	SCHISM_SDL12_SYM(mutexP);
	SCHISM_SDL12_SYM(mutexV);

	SCHISM_SDL12_SYM(CreateCond);
	SCHISM_SDL12_SYM(DestroyCond);
	SCHISM_SDL12_SYM(CondSignal);
	SCHISM_SDL12_SYM(CondWait);
	SCHISM_SDL12_SYM(CondWaitTimeout);

	SCHISM_SDL12_SYM(CreateSemaphore);
	SCHISM_SDL12_SYM(DestroySemaphore);
	SCHISM_SDL12_SYM(SemPost);
	SCHISM_SDL12_SYM(SemWait);
	SCHISM_SDL12_SYM(SemWaitTimeout);

	return 0;
}

static int sdl12_threads_init(void)
{
	if (!sdl12_init())
		return 0;

	if (sdl12_threads_load_syms())
		return 0;

	return 1;
}

static void sdl12_threads_quit(void)
{
	sdl12_quit();
}

//////////////////////////////////////////////////////////////////////////////

const schism_mt_backend_t schism_mt_backend_sdl12 = {
	.init = sdl12_threads_init,
	.quit = sdl12_threads_quit,

	.thread_create = sdl12_thread_create,
	.thread_wait = sdl12_thread_wait,
	.thread_set_priority = sdl12_thread_set_priority,
	.thread_id = sdl12_thread_id,

	.mutex_create = sdl12_mutex_create,
	.mutex_delete = sdl12_mutex_delete,
	.mutex_lock = sdl12_mutex_lock,
	.mutex_unlock = sdl12_mutex_unlock,

	.cond_create = sdl12_cond_create,
	.cond_delete = sdl12_cond_delete,
	.cond_signal = sdl12_cond_signal,
	.cond_wait = sdl12_cond_wait,
	.cond_wait_timeout = sdl12_cond_wait_timeout,

	.sem_create = sdl12_sem_create,
	.sem_delete = sdl12_sem_delete,
	.sem_post = sdl12_sem_post,
	.sem_wait = sdl12_sem_wait,
	.sem_wait_timeout = sdl12_sem_wait_timeout,
};
