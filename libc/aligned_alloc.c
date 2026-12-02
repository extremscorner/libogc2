/*-------------------------------------------------------------

aligned_alloc.c -- Aligned memory allocation

Copyright (C) 2026 Extrems' Corner.org

This software is provided 'as-is', without any express or implied
warranty.  In no event will the authors be held liable for any
damages arising from the use of this software.

Permission is granted to anyone to use this software for any
purpose, including commercial applications, and to alter it and
redistribute it freely, subject to the following restrictions:

1.	The origin of this software must not be misrepresented; you
must not claim that you wrote the original software. If you use
this software in a product, an acknowledgment in the product
documentation would be appreciated but is not required.

2.	Altered source versions must be plainly marked as such, and
must not be misrepresented as being the original software.

3.	This notice may not be removed or altered from any source
distribution.

-------------------------------------------------------------*/

#include <errno.h>
#include <malloc.h>
#include <stddef.h>
#include <stdlib.h>

void *aligned_alloc(size_t alignment, size_t bytes)
{
	if (alignment == 0)
		return malloc(bytes);

	if (alignment & (alignment - 1)) {
		errno = EINVAL;
		return NULL;
	}

	if (bytes > -alignment)
		return memalign(alignment, bytes);

	// Taking some creative liberties.
	return memalign(alignment, (bytes + alignment - 1) & ~(alignment - 1));
}

void *mspace_aligned_alloc(mspace msp, size_t alignment, size_t bytes)
{
	if (alignment == 0)
		return mspace_malloc(msp, bytes);

	if (alignment & (alignment - 1)) {
		errno = EINVAL;
		return NULL;
	}

	if (bytes > -alignment)
		return mspace_memalign(msp, alignment, bytes);

	return mspace_memalign(msp, alignment, (bytes + alignment - 1) & ~(alignment - 1));
}
