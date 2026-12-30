/*
FUNCTION
<<__malloc_lock>>, <<__malloc_unlock>>--lock malloc pool

INDEX
	__malloc_lock
INDEX
	__malloc_unlock

ANSI_SYNOPSIS
	#include <malloc.h>
	void __malloc_lock (void *<[reent]>);
	void __malloc_unlock (void *<[reent]>);

TRAD_SYNOPSIS
	void __malloc_lock(<[reent]>)
	char *<[reent]>;

	void __malloc_unlock(<[reent]>)
	char *<[reent]>;

DESCRIPTION
The <<malloc>> family of routines call these functions when they need
to lock the memory pool.  The version of these routines supplied in
the library does not do anything.  If multiple threads of execution
can call <<malloc>>, or if <<malloc>> can be called reentrantly, then
you need to define your own versions of these functions in order to
safely lock the memory pool during a call.  If you do not, the memory
pool may become corrupted.

A call to <<malloc>> may call <<__malloc_lock>> recursively; that is,
the sequence of calls may go <<__malloc_lock>>, <<__malloc_lock>>,
<<__malloc_unlock>>, <<__malloc_unlock>>.  Any implementation of these
routines must be careful to avoid causing a thread to wait for a lock
that it already holds.
*/

#include <malloc.h>

/* changed for this game: the EE heap uses a recursive kernel semaphore.  */
extern int GetThreadId (void);
extern int WaitSema (int);
extern int SignalSema (int);
extern int __sce_sema_id;

static int __malloc_lock_owner = -1;
static int call_count = 0;

void
__malloc_lock (ptr)
     struct _reent *ptr;
{
  int id = GetThreadId ();

  if (__malloc_lock_owner == id)
    {
      call_count++;
      return;
    }
  WaitSema (__sce_sema_id);
  __malloc_lock_owner = id;
  call_count++;
}

void
__malloc_unlock (ptr)
     struct _reent *ptr;
{
  /* changed for this game: release only after the outermost call.  */
  if (--call_count == 0)
    {
      __malloc_lock_owner = -1;
      SignalSema (__sce_sema_id);
    }
}
