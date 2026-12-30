/* malign.c -- a wrapper for memalign_r.  */

#include <_ansi.h>
#include <reent.h>
#include <stdlib.h>
#include <malloc.h>

#ifndef _REENT_ONLY

_PTR
_DEFUN (memalign, (align, nbytes),
	size_t align _AND
	size_t nbytes)
{
  /* changed for this game: lock around the reentrant heap call.  */
  _PTR result;
  __malloc_lock (_REENT);
  result = _memalign_r (_REENT, align, nbytes);
  __malloc_unlock (_REENT);
  return result;
}

#endif
