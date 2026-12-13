/* 
* Copyright (c) 2025-present W.K. ( _Sqyd_ / Sqydev )
* Github: https://github.com/Sqydev
* GPG Fingerprint: 6DC2516B0DFDA9C59661650722F7B8A777F33B56
*
* This software is provided "as-is", without any express or implied warranty. In no event
* will the authors be held liable for any damages arising from the use of this software.
*
* Permission is granted to anyone to use this software for any purpose, including commercial
* applications, and to alter it and redistribute it freely, subject to the following restrictions:
*
* 1. Non-Misrepresentation: The origin of this software must not be misrepresented; 
*    you must not claim that you wrote the original software. An acknowledgment in 
*    product documentation is appreciated but not required.
*
* 2. Source-Level Copyleft: Any altered versions (forks) of this software's source code, 
*    or files containing significant portions of this code, must be distributed under 
*    these same license terms. Such modified source code must be made publicly available 
*    to any recipient, even if used over a network (SaaS).
* 
* 3. Proprietary Integration: This software may be integrated into, linked with, or 
*    used as a component of proprietary and closed-source products. In such cases, 
*    the surrounding proprietary application code does not need to be disclosed, 
*    provided that the original or modified source code of THIS software remains 
*    available under the terms of Section 2.
*
* 4. Persistent Metadata: All original credits, including those in the source code headers 
*    and binary metadata (e.g., ELF .comment section, PE StringFileInfo, or equivalent), 
*    must not be removed. You may add your own credits to forks, provided the original 
*    authorship remains clearly identified.
* 
* 5. Notice Retention: This license notice may not be removed or altered from any 
*    source or binary distribution.
*/

#ifndef SHL_CORDOR_INCLUDED
#define SHL_CORDOR_INCLUDED

#include <stdbool.h>
#include <stddef.h>
#include <stdlib.h>
#include <string.h>

#ifdef __cplusplus
extern "C" {
#endif

#ifndef SHL_AUTO
	typedef size_t shl_size_t;
	#define SHL_AUTO ((size_t)-1)
#endif

typedef enum shl_cordor_growth {
	SHL_CORDOR_GROW_LEAP,
	SHL_CORDOR_GROW_STEP,
} shl_cordor_growth;

void* shl_cordorV_create(void* values, size_t element_size, size_t size);
void shl_cordorV_free(void* vector);

void* shl_cordorV_dup(void* vector, bool cap_is_len);

bool shl_cordorV_reserve(void* vector, size_t size);
bool shl_cordorV_cut(void* vector, size_t size);
bool shl_cordorV_reserve_relative(void* vector, size_t size);
bool shl_cordorV_cut_relative(void* vector, size_t size);
bool shl_cordorV_tighten(void* vector);
bool shl_cordorV_clear(void* vector, bool keepCapacity);

bool shl_cordorV_append(void* vector, const void* item);
bool shl_cordorV_append_growth(void* vector, const void* item, shl_cordor_growth growth);

size_t shl_cordorV_len(void* vector);
size_t shl_cordorV_capacity(void* vector);
bool shl_cordorV_hollow(void* vector);

#ifdef __cplusplus
}
#endif

#ifdef SHL_CORDOR_IMPLEMENTATION

void* shl_cordorV_create(void* values, size_t element_size, size_t size) {
	if(!element_size || !size) { return NULL; }

	size_t* alloc = malloc(element_size * size + (3 * sizeof(size_t)));
	if(!alloc) { return NULL; }

	void* vec = (char*)alloc + (3 * sizeof(size_t));

	alloc[0] = size; // cap
	alloc[1] = size; // len
	alloc[2] = element_size; // element_size

	if(values) {
		memcpy(vec, values, element_size * size);
	}

	return vec;
}

void shl_cordorV_free(void* vector) { void* vec = &vector - (3 * sizeof(size_t)); if(vec) { free(&vector - (3 * sizeof(size_t))); } }

void* shl_cordorV_dup(void* vector, bool cap_is_len);

bool shl_cordorV_reserve(void* vector, size_t size);
bool shl_cordorV_cut(void* vector, size_t size);
bool shl_cordorV_tighten(void* vector);
bool shl_cordorV_clear(void* vector, bool keepCapacity);

bool shl_cordorV_append(void* vector, const void* item);
bool shl_cordorV_append_growth(void* vector, const void* item, shl_cordor_growth growth);

size_t shl_cordorV_len(void* vector);
size_t shl_cordorV_capacity(void* vector);
bool shl_cordorV_hollow(void* vector);

#endif

#endif
