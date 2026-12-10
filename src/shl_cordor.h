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

typedef enum shl_cordor_growth {
	SHL_CORDOR_GROW_LEAP,
	SHL_CORDOR_GROW_STEP,
} shl_cordor_growth;

void* shl_cordorV_create(void* values, size_t element_size, size_t size);
void shl_cordorV_free(void* vector);

void* shl_cordorV_dup(void* vector, bool cap_is_len);

bool shl_cordorV_reserve(void* vector, size_t size);
bool shl_cordorV_tighten(void* vector);
bool shl_cordorV_clear(void* vector, bool keepCapacity);

bool shl_cordorV_append(void* vector, const void* item);
bool shl_cordorV_append_growth(void* vector, const void* item, shl_cordor_growth growth);
bool shl_cordorV_insert(void* vector, size_t index, const void* item);
bool shl_cordorV_insert_growth(void* vector, size_t index, const void* item, shl_cordor_growth growth);
bool shl_cordorV_erase(void* vector, size_t index, size_t count);
bool shl_cordorV_erase_growth(void* vector, size_t index, size_t count, shl_cordor_growth growth);

bool shl_cordorV_remove_last(void* vector, void* out);
void* shl_cordorV_peek_last(void* vector);
void* shl_cordorV_at(void* vector, size_t index);

size_t shl_cordorV_len(void* vector);
size_t shl_cordorV_capacity(void* vector);
bool shl_cordorV_hollow(void* vector);


void* shl_cordorS_create(size_t element_size, size_t size);
void* shl_cordorS_copy(void* stack, bool cap_is_len);
void shl_cordorS_free(void* stack);

bool shl_cordorS_reserve(void* stack, size_t capacity);
bool shl_cordorS_tighten(void* stack);
bool shl_cordorS_clear(void* stack, bool keepCapacity);

bool shl_cordorS_push(void* stack, const void* item);
bool shl_cordorS_push_growth(void* stack, const void* item, shl_cordor_growth growth);
bool shl_cordorS_pop(void* stack, void* out);
void* shl_cordorS_peek(void* stack);
void* shl_cordorS_at(void* stack, size_t index);

size_t shl_cordorS_len(void* stack);
size_t shl_cordorS_capacity(void* stack);
bool shl_cordorS_hollow(void* stack);


void* shl_cordorQ_create(size_t element_size, size_t size);
void* shl_cordorQ_copy(void* queue, bool cap_is_len);
void shl_cordorQ_free(void* queue);

bool shl_cordorQ_reserve(void* queue, size_t size);
bool shl_cordorQ_tighten(void* queue);
bool shl_cordorQ_clear(void* queue, bool keepCapacity);

bool shl_cordorQ_enqueue(void* queue, const void* item);
bool shl_cordorQ_enqueue_growth(void* queue, const void* item, shl_cordor_growth growth);
bool shl_cordorQ_dequeue(void* queue, void* out);
void* shl_cordorQ_peek_front(void* queue);
void* shl_cordorQ_peek_back(void* queue);
void* shl_cordorQ_at(void* queue, size_t index);

size_t shl_cordorQ_len(void* queue);
size_t shl_cordorQ_capacity(void* queue);
bool shl_cordorQ_hollow(void* queue);


void* shl_cordorDQ_create(size_t element_size, size_t size);
void* shl_cordorDQ_copy(void* deque, bool cap_is_len);
void shl_cordorDQ_free(void* deque);

bool shl_cordorDQ_reserve(void* deque, size_t size);
bool shl_cordorDQ_tighten(void* deque);
bool shl_cordorDQ_clear(void* deque, bool keepCapacity);

bool shl_cordorDQ_append_front(void* deque, const void* item);
bool shl_cordorDQ_append_back(void* deque, const void* item);
bool shl_cordorDQ_append_front_growth(void* deque, const void* item, shl_cordor_growth growth);
bool shl_cordorDQ_append_back_growth(void* deque, const void* item, shl_cordor_growth growth);
bool shl_cordorDQ_remove_front(void* deque, void* out);
bool shl_cordorDQ_remove_back(void* deque, void* out);
void* shl_cordorDQ_peek_front(void* deque);
void* shl_cordorDQ_peek_back(void* deque);
void* shl_cordorDQ_at(void* deque, size_t index);

size_t shl_cordorDQ_len(void* deque);
size_t shl_cordorDQ_capacity(void* deque);
bool shl_cordorDQ_hollow(void* deque);


void* shl_cordorSLL_create(size_t element_size, size_t size);
void shl_cordorSLL_free(void* list);

bool shl_cordorSLL_prepend(void* list, const void* item);
bool shl_cordorSLL_append(void* list, const void* item);
bool shl_cordorSLL_insert(void* list, size_t index, const void* item);
bool shl_cordorSLL_remove_front(void* list, void* out);
bool shl_cordorSLL_remove_back(void* list, void* out);
bool shl_cordorSLL_erase(void* list, size_t index);
bool shl_cordorSLL_clear(void* list);

void* shl_cordorSLL_peek_front(void* list);
void* shl_cordorSLL_peek_back(void* list);
void* shl_cordorSLL_at(void* list, size_t index);

size_t shl_cordorSLL_len(void* list);
bool shl_cordorSLL_hollow(void* list);


void* shl_cordorDLL_create(size_t element_size, size_t size);
void shl_cordorDLL_free(void* list);

bool shl_cordorDLL_prepend(void* list, const void* item);
bool shl_cordorDLL_append(void* list, const void* item);
bool shl_cordorDLL_insert(void* list, size_t index, const void* item);
bool shl_cordorDLL_remove_front(void* list, void* out);
bool shl_cordorDLL_remove_back(void* list, void* out);
bool shl_cordorDLL_erase(void* list, size_t index);
bool shl_cordorDLL_clear(void* list);
void shl_cordorDLL_reverse(void* list);

void* shl_cordorDLL_peek_front(void* list);
void* shl_cordorDLL_peek_back(void* list);
void* shl_cordorDLL_at(void* list, size_t index);

size_t shl_cordorDLL_len(void* list);
bool shl_cordorDLL_hollow(void* list);


void* shl_cordorRB_create(size_t element_size, size_t size);
void shl_cordorRB_free(void* ring);

bool shl_cordorRB_reserve(void* ring, size_t size);
bool shl_cordorRB_clear(void* ring);

bool shl_cordorRB_write(void* ring, const void* item);
bool shl_cordorRB_write_overwrite(void* ring, const void* item);
bool shl_cordorRB_read(void* ring, void* out);
void* shl_cordorRB_peek_front(void* ring);
void* shl_cordorRB_peek_back(void* ring);
void* shl_cordorRB_at(void* ring, size_t index);

size_t shl_cordorRB_len(void* ring);
size_t shl_cordorRB_capacity(void* ring);
bool shl_cordorRB_hollow(void* ring);
bool shl_cordorRB_full(void* ring);

#ifdef __cplusplus
}
#endif

#ifdef SHL_CORDOR_IMPLEMENTATION

void* shl_cordorV_create(void* values, size_t element_size, size_t size) {
	if(!element_size || !size) { return NULL; }

	size_t* alloc = malloc(element_size * size + (3 * sizeof(size_t)));
	if(!alloc) { return NULL; }

	void* vec = &alloc + (3 * sizeof(size_t));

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
bool shl_cordorV_tighten(void* vector);
bool shl_cordorV_clear(void* vector, bool keepCapacity);

bool shl_cordorV_append(void* vector, const void* item);
bool shl_cordorV_append_growth(void* vector, const void* item, shl_cordor_growth growth);
bool shl_cordorV_insert(void* vector, size_t index, const void* item);
bool shl_cordorV_insert_growth(void* vector, size_t index, const void* item, shl_cordor_growth growth);
bool shl_cordorV_erase(void* vector, size_t index, size_t count);
bool shl_cordorV_erase_growth(void* vector, size_t index, size_t count, shl_cordor_growth growth);

bool shl_cordorV_remove_last(void* vector, void* out);
void* shl_cordorV_peek_last(void* vector);
void* shl_cordorV_at(void* vector, size_t index);

size_t shl_cordorV_len(void* vector);
size_t shl_cordorV_capacity(void* vector);
bool shl_cordorV_hollow(void* vector);


void* shl_cordorS_create(size_t element_size, size_t size);
void* shl_cordorS_copy(void* stack, bool cap_is_len);
void shl_cordorS_free(void* stack);

bool shl_cordorS_reserve(void* stack, size_t capacity);
bool shl_cordorS_tighten(void* stack);
bool shl_cordorS_clear(void* stack, bool keepCapacity);

bool shl_cordorS_push(void* stack, const void* item);
bool shl_cordorS_push_growth(void* stack, const void* item, shl_cordor_growth growth);
bool shl_cordorS_pop(void* stack, void* out);
void* shl_cordorS_peek(void* stack);
void* shl_cordorS_at(void* stack, size_t index);

size_t shl_cordorS_len(void* stack);
size_t shl_cordorS_capacity(void* stack);
bool shl_cordorS_hollow(void* stack);


void* shl_cordorQ_create(size_t element_size, size_t size);
void* shl_cordorQ_copy(void* queue, bool cap_is_len);
void shl_cordorQ_free(void* queue);

bool shl_cordorQ_reserve(void* queue, size_t size);
bool shl_cordorQ_tighten(void* queue);
bool shl_cordorQ_clear(void* queue, bool keepCapacity);

bool shl_cordorQ_enqueue(void* queue, const void* item);
bool shl_cordorQ_enqueue_growth(void* queue, const void* item, shl_cordor_growth growth);
bool shl_cordorQ_dequeue(void* queue, void* out);
void* shl_cordorQ_peek_front(void* queue);
void* shl_cordorQ_peek_back(void* queue);
void* shl_cordorQ_at(void* queue, size_t index);

size_t shl_cordorQ_len(void* queue);
size_t shl_cordorQ_capacity(void* queue);
bool shl_cordorQ_hollow(void* queue);


void* shl_cordorDQ_create(size_t element_size, size_t size);
void* shl_cordorDQ_copy(void* deque, bool cap_is_len);
void shl_cordorDQ_free(void* deque);

bool shl_cordorDQ_reserve(void* deque, size_t size);
bool shl_cordorDQ_tighten(void* deque);
bool shl_cordorDQ_clear(void* deque, bool keepCapacity);

bool shl_cordorDQ_append_front(void* deque, const void* item);
bool shl_cordorDQ_append_back(void* deque, const void* item);
bool shl_cordorDQ_append_front_growth(void* deque, const void* item, shl_cordor_growth growth);
bool shl_cordorDQ_append_back_growth(void* deque, const void* item, shl_cordor_growth growth);
bool shl_cordorDQ_remove_front(void* deque, void* out);
bool shl_cordorDQ_remove_back(void* deque, void* out);
void* shl_cordorDQ_peek_front(void* deque);
void* shl_cordorDQ_peek_back(void* deque);
void* shl_cordorDQ_at(void* deque, size_t index);

size_t shl_cordorDQ_len(void* deque);
size_t shl_cordorDQ_capacity(void* deque);
bool shl_cordorDQ_hollow(void* deque);


void* shl_cordorSLL_create(size_t element_size, size_t size);
void shl_cordorSLL_free(void* list);

bool shl_cordorSLL_prepend(void* list, const void* item);
bool shl_cordorSLL_append(void* list, const void* item);
bool shl_cordorSLL_insert(void* list, size_t index, const void* item);
bool shl_cordorSLL_remove_front(void* list, void* out);
bool shl_cordorSLL_remove_back(void* list, void* out);
bool shl_cordorSLL_erase(void* list, size_t index);
bool shl_cordorSLL_clear(void* list);

void* shl_cordorSLL_peek_front(void* list);
void* shl_cordorSLL_peek_back(void* list);
void* shl_cordorSLL_at(void* list, size_t index);

size_t shl_cordorSLL_len(void* list);
bool shl_cordorSLL_hollow(void* list);


void* shl_cordorDLL_create(size_t element_size, size_t size);
void shl_cordorDLL_free(void* list);

bool shl_cordorDLL_prepend(void* list, const void* item);
bool shl_cordorDLL_append(void* list, const void* item);
bool shl_cordorDLL_insert(void* list, size_t index, const void* item);
bool shl_cordorDLL_remove_front(void* list, void* out);
bool shl_cordorDLL_remove_back(void* list, void* out);
bool shl_cordorDLL_erase(void* list, size_t index);
bool shl_cordorDLL_clear(void* list);
void shl_cordorDLL_reverse(void* list);

void* shl_cordorDLL_peek_front(void* list);
void* shl_cordorDLL_peek_back(void* list);
void* shl_cordorDLL_at(void* list, size_t index);

size_t shl_cordorDLL_len(void* list);
bool shl_cordorDLL_hollow(void* list);


void* shl_cordorRB_create(size_t element_size, size_t size);
void shl_cordorRB_free(void* ring);

bool shl_cordorRB_reserve(void* ring, size_t size);
bool shl_cordorRB_clear(void* ring);

bool shl_cordorRB_write(void* ring, const void* item);
bool shl_cordorRB_write_overwrite(void* ring, const void* item);
bool shl_cordorRB_read(void* ring, void* out);
void* shl_cordorRB_peek_front(void* ring);
void* shl_cordorRB_peek_back(void* ring);
void* shl_cordorRB_at(void* ring, size_t index);

size_t shl_cordorRB_len(void* ring);
size_t shl_cordorRB_capacity(void* ring);
bool shl_cordorRB_hollow(void* ring);

#endif

#endif
