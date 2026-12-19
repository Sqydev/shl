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

#ifdef __cplusplus
extern "C" {
#endif

typedef enum shl_cordor_growth {
	SHL_CORDOR_GROW_LEAP,
	SHL_CORDOR_GROW_STEP,
} shl_cordor_growth;

#ifndef SHL_MACROS_DEFINED
	#define SHL_MACROS_DEFINED

	typedef size_t shl_size_t;
	#define SHL_AUTO ((size_t)-1)
	#define SHL_ERROR ((size_t)-2)
#endif

typedef struct shl_vector {
	void* data;

	const size_t* length;
	const size_t* capacity;
	const size_t* element_size;

	shl_cordor_growth growth;
} shl_vector;

shl_vector shl_vector_empty(void);
shl_vector shl_vector_create(size_t element_size, size_t capacity);
void shl_vector_free(shl_vector* vector);

shl_vector shl_vector_duplicate(shl_vector vector, bool keep_capacity);

bool shl_vector_reserve(shl_vector* vector, size_t size);
bool shl_vector_reserve_objective(shl_vector* vector, size_t capacity);
bool shl_vector_tighten(shl_vector* vector);
bool shl_vector_clear(shl_vector* vector, bool keep_capacity);

bool shl_vector_append(shl_vector* vector, const void* item);
bool shl_vector_appendm(shl_vector* vector, const void* items, size_t count);
bool shl_vector_append_growth(shl_vector* vector, const void* item, shl_cordor_growth growth);
bool shl_vector_appendm_growth(shl_vector* vector, const void* items, size_t count, shl_cordor_growth growth);

bool shl_vector_insert(shl_vector* vector, size_t index, const void* item);
bool shl_vector_insert_growth(shl_vector* vector, size_t index, const void* item, shl_cordor_growth growth);
bool shl_vector_erase(shl_vector* vector, size_t index, size_t count);
bool shl_vector_remove_last(shl_vector* vector, void* out);

void* shl_vector_peek_last(shl_vector vector);

size_t shl_vector_compare(shl_vector a, shl_vector b, bool data_only);
bool shl_vector_same(shl_vector a, shl_vector b, bool data_only);

#ifdef __cplusplus
}
#endif

#ifdef SHL_CORDOR_IMPLEMENTATION

shl_vector shl_vector_empty(void) { return (shl_vector){ NULL, NULL, NULL, NULL, SHL_CORDOR_GROW_LEAP }; }

shl_vector shl_vector_create(size_t element_size, size_t capacity);
void shl_vector_free(shl_vector* vector);

shl_vector shl_vector_duplicate(shl_vector vector, bool keep_capacity);

bool shl_vector_reserve(shl_vector* vector, size_t size);
bool shl_vector_reserve_objective(shl_vector* vector, size_t capacity);
bool shl_vector_tighten(shl_vector* vector);
bool shl_vector_clear(shl_vector* vector, bool keep_capacity);

bool shl_vector_append(shl_vector* vector, const void* item);
bool shl_vector_appendm(shl_vector* vector, const void* items, size_t count);
bool shl_vector_append_growth(shl_vector* vector, const void* item, shl_cordor_growth growth);
bool shl_vector_appendm_growth(shl_vector* vector, const void* items, size_t count, shl_cordor_growth growth);

bool shl_vector_insert(shl_vector* vector, size_t index, const void* item);
bool shl_vector_insert_growth(shl_vector* vector, size_t index, const void* item, shl_cordor_growth growth);
bool shl_vector_erase(shl_vector* vector, size_t index, size_t count);
bool shl_vector_remove_last(shl_vector* vector, void* out);

void* shl_vector_peek_last(shl_vector vector);

size_t shl_vector_compare(shl_vector a, shl_vector b, bool data_only);
bool shl_vector_same(shl_vector a, shl_vector b, bool data_only);

#endif

#endif
