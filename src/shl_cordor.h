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

#include <errno.h>
#include <string.h>
#include <stdlib.h>

shl_vector shl_vector_empty(void) {
	shl_vector empty = { NULL, NULL, NULL, NULL, SHL_CORDOR_GROW_LEAP };
	return empty;
}

shl_vector shl_vector_create(size_t element_size, size_t capacity) {
	if(element_size == 0) { errno = EINVAL; return shl_vector_empty(); }

	size_t* alloc = malloc((capacity * element_size) + (3 * sizeof(size_t)));
	if(!alloc) { errno = ENOMEM; return shl_vector_empty(); }

	shl_vector vector;

	vector.data = (char*)alloc + (3 * sizeof(size_t));

	alloc[0] = capacity; vector.capacity = &alloc[0];
	alloc[1] = 0; vector.length = &alloc[1];
	alloc[2] = element_size; vector.element_size = &alloc[2];

	memset(vector.data, 0, capacity * element_size);

	vector.growth = SHL_CORDOR_GROW_LEAP;

	return vector;
}

void shl_vector_free(shl_vector* vector) {
	if(!vector || !vector->capacity) { return; }

	free((void*)vector->capacity);

	vector->data = NULL;
	vector->length = NULL;
	vector->capacity = NULL;
	vector->element_size = NULL;

	vector->growth = SHL_CORDOR_GROW_LEAP;
}

shl_vector shl_vector_duplicate(shl_vector vector, bool keep_capacity) {
	if(!vector.data || !vector.capacity || !vector.length || !vector.element_size || *vector.length > *vector.capacity) { errno = EINVAL; return shl_vector_empty(); }

	size_t capacity = keep_capacity ? *vector.length : *vector.capacity;

	size_t* alloc = malloc((capacity * *vector.element_size) + (3 * sizeof(size_t)));
	if(!alloc) { errno = ENOMEM; return shl_vector_empty(); }

	char* alloData = (char*)alloc + (3 * sizeof(size_t));
	memset(alloData, 0, capacity * *vector.element_size);

	alloc[0] = capacity;
	alloc[1] = *vector.length;
	alloc[2] = *vector.element_size;

	memcpy(alloData, vector.data, *vector.length * *vector.element_size);

	shl_vector result;

	result.data = alloData;
	result.capacity = alloc;
	result.length = &alloc[1];
	result.element_size = &alloc[2];

	result.growth = vector.growth;

	return result;
}

bool shl_vector_reserve(shl_vector* vector, size_t size) {
	if(!vector || !vector->capacity) { errno = EINVAL; return false; }
	return shl_vector_reserve_objective(vector, *vector->capacity + size);
}

bool shl_vector_reserve_objective(shl_vector* vector, size_t capacity) {
	if(!vector || !vector->capacity || !vector->length || !vector->element_size || *vector->length > capacity) { errno = EINVAL; return false; }

	size_t* alloc = realloc((size_t*)vector->capacity, (capacity * *vector->element_size) + (3 * sizeof(size_t)));
	if(!alloc) { errno = ENOMEM; return false; }

	alloc[0] = capacity;

	vector->data = (char*)alloc + (3 * sizeof(size_t));
	vector->capacity = alloc;
	vector->length = &alloc[1];
	vector->element_size = &alloc[2];

	return true;
}

bool shl_vector_tighten(shl_vector* vector) {
	if(!vector || !vector->length || !vector->element_size) { errno = EINVAL; return false; }
	if(!vector->capacity || *vector->length == *vector->capacity) { return true; }

	size_t length = *vector->length;
	size_t element_size = *vector->element_size;

	size_t* alloc = realloc((void*)vector->capacity, (length * element_size) + (3 * sizeof(size_t)));
	if(!alloc) { errno = ENOMEM; return false; }

	alloc[0] = length;
	alloc[1] = length;
	alloc[2] = element_size;

	vector->data = alloc + (3 * sizeof(size_t));
	vector->capacity = alloc;
	vector->length = &alloc[1];
	vector->element_size = &alloc[2];

	return true;
}

bool shl_vector_clear(shl_vector* vector, bool keep_capacity) {
	if(!vector) { errno = EINVAL; return false; }
	if(!vector->capacity) { return true; }

	if(!keep_capacity) {
		if(!vector->element_size) { errno = EINVAL; return false; }

		size_t element_size = *vector->element_size;
		size_t* alloc = realloc((void*)vector->capacity, (3 * sizeof(size_t)));
		if(!alloc) { errno = ENOMEM; return false; }

		alloc[0] = 0;
		alloc[1] = 0;
		alloc[2] = element_size;

		vector->data = alloc + (3 * sizeof(size_t));
		vector->capacity = alloc;
		vector->length = &alloc[1];
		vector->element_size = &alloc[2];
	}
	else {
		if(!vector->data || !vector->length) {
			errno = EINVAL;
			return false;
		}
		*(size_t*)vector->length = 0;
	}

	return true;
}

bool shl_vector_append(shl_vector* vector, const void* item) { return shl_vector_append_growth(vector, item, vector->growth); }
bool shl_vector_appendm(shl_vector* vector, const void* items, size_t count) { return shl_vector_appendm_growth(vector, items, count, vector->growth); }

bool shl_vector_append_growth(shl_vector* vector, const void* item, shl_cordor_growth growth) {
	if(!vector || !item || !vector->capacity || !vector->length || !vector->element_size) { errno = EINVAL; return false; }

	if(*vector->length + 1 > *vector->capacity) {
		size_t new_cap = 0;

		switch(growth) {
			case SHL_CORDOR_GROW_STEP: {
				new_cap = *vector->capacity + 1;
				break;
			}
			case SHL_CORDOR_GROW_LEAP: {
				new_cap = *vector->capacity != 0 ? (*vector->capacity + 1) * 2 : 1;
				break;
			}
		}

		if(!shl_vector_reserve_objective(vector, new_cap)) {
			return false;
		}
	}

	memcpy(vector->data + *vector->length * *vector->element_size, item, 1 * *vector->element_size);
	*(size_t*)vector->length = *vector->length + 1;

	return true;
}

bool shl_vector_appendm_growth(shl_vector* vector, const void* items, size_t count, shl_cordor_growth growth) {
	if(!vector || !items || !vector->capacity || !vector->length || !vector->element_size) { errno = EINVAL; return false; }
	if(count == 0) { return true; }

	if(*vector->length + count > *vector->capacity) {
		size_t new_cap = 0;

		switch(growth) {
			case SHL_CORDOR_GROW_STEP: {
				new_cap = *vector->capacity + count;
				break;
			}
			case SHL_CORDOR_GROW_LEAP: {
				new_cap = *vector->capacity != 0 ? (*vector->capacity + count) * 2 : count;
				break;
			}
		}

		if(!shl_vector_reserve_objective(vector, new_cap)) {
			return false;
		}
	}

	memcpy(vector->data + *vector->length * *vector->element_size, items, count * *vector->element_size);
	*(size_t*)vector->length = *vector->length + count;

	return true;
}

bool shl_vector_insert(shl_vector* vector, size_t index, const void* item) { return shl_vector_insert_growth(vector, index, item, vector->growth); }

bool shl_vector_insert_growth(shl_vector* vector, size_t index, const void* item, shl_cordor_growth growth) {
	if(!vector || !item || !vector->capacity || !vector->length || !vector->element_size || index > *vector->length) { errno = EINVAL; return false; }

	if(*vector->length + 1 > *vector->capacity) {
		size_t new_cap = 0;

		switch(growth) {
			case SHL_CORDOR_GROW_STEP: {
				new_cap = *vector->capacity + 1;
				break;
			}
			case SHL_CORDOR_GROW_LEAP: {
				new_cap = *vector->capacity != 0 ? *vector->capacity * 2 : 1;
				break;
			}
		}

		if(!shl_vector_reserve_objective(vector, new_cap)) {
			return false;
		}
	}

	if(index < *vector->length) {
		memmove(vector->data + (index + 1) * *vector->element_size, vector->data + (index * *vector->element_size), (*vector->length - index) * (*vector->element_size));
	}

	memcpy(vector->data + (index * *vector->element_size), item, *vector->element_size);
	*(size_t*)vector->length = *vector->length + 1;

	return true;
}

bool shl_vector_erase(shl_vector* vector, size_t index, size_t count) {
	if(!vector || !vector->data || !vector->capacity || !vector->length || !vector->element_size) { errno = EINVAL; return false; }
	if(count == 0) { return true; }
	if(index > *vector->length || count > *vector->length - index) { errno = EINVAL; return false; }

	if(index + count < *vector->length) {
		memmove(vector->data + (index * *vector->element_size), vector->data + ((index + count) * *vector->element_size), (*vector->length - (index + count)) * *vector->element_size);
	}

	*(size_t*)vector->length = *vector->length - count;

	return true;
}

bool shl_vector_remove_last(shl_vector* vector, void* out) {
	if(!vector || !vector->data || !vector->capacity || !vector->length || !vector->element_size || *vector->length == 0) { errno = EINVAL; return false; }

	*(size_t*)vector->length = *vector->length - 1;

	if(out) {
		memcpy(out, vector->data + (*vector->length * *vector->element_size), *vector->element_size);
	}

	return true;
}

void* shl_vector_peek_last(shl_vector vector) {
	if(!vector.data || !vector.length || !vector.element_size || *vector.length == 0) { errno = EINVAL; return NULL; }

	return vector.data + ((*vector.length - 1) * *vector.element_size);
}

size_t shl_vector_compare(shl_vector a, shl_vector b, bool data_only) {
	if(!a.data || !a.capacity || !a.length || !a.element_size) { errno = EINVAL; return SHL_ERROR; }
	if(!b.data || !b.capacity || !b.length || !b.element_size) { errno = EINVAL; return SHL_ERROR; }

	size_t diff = 0;

	if(!data_only) {
		diff += *a.length > *b.length ? *a.length - *b.length : *b.length - *a.length;
		diff += *a.capacity > *b.capacity ? *a.capacity - *b.capacity : *b.capacity - *a.capacity;
		if(a.growth != b.growth) { diff++; }
	}

	if(*a.element_size != *b.element_size) {
		return diff + (*a.element_size > *b.element_size ? *a.element_size - *b.element_size : *b.element_size - *a.element_size);
	}

	{
		size_t min_len = *a.length < *b.length ? *a.length : *b.length;
		size_t max_len = *a.length > *b.length ? *a.length : *b.length;
		size_t i = 0;
		while(i < min_len * (*a.element_size)) {
			if(((unsigned char*)a.data)[i] != ((unsigned char*)b.data)[i]) { diff++; }
			i++;
		}
		diff += (max_len - min_len) * (*a.element_size);
	}

	return diff;
}

bool shl_vector_same(shl_vector a, shl_vector b, bool data_only) {
	return shl_vector_compare(a, b, data_only) == 0;
}

#endif

#endif
