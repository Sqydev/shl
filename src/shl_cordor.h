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

typedef struct shl_cordor_vector {
	void* data;
	const size_t* length;
	const size_t* capacity;
	const size_t* elementSize;

	shl_cordor_growth growth;
} shl_cordor_vector;

// Pass this as the size to measure the contents with strlen.
// SIZE_MAX can never be a valid allocation size, so no usable size is lost.
#define SHL_CORDOR_AUTO ((size_t)-1)

shl_cordor_vector shl_cordorV_create(size_t elementSize, size_t size);
void shl_cordorV_free(shl_cordor_vector* vector);

shl_cordor_vector shl_cordorV_dup(shl_cordor_vector vector, bool cap_is_len);

bool shl_cordorV_reserve(shl_cordor_vector* vector, size_t size);
bool shl_cordorV_tighten(shl_cordor_vector* vector);
bool shl_cordorV_clear(shl_cordor_vector* vector, bool keepCapacity);

bool shl_cordorV_append(shl_cordor_vector* vector, const void* item);
bool shl_cordorV_append_growth(shl_cordor_vector* vector, const void* item, shl_cordor_growth growth);
bool shl_cordorV_insert(shl_cordor_vector* vector, size_t index, const void* item);
bool shl_cordorV_insert_growth(shl_cordor_vector* vector, size_t index, const void* item, shl_cordor_growth growth);
bool shl_cordorV_erase(shl_cordor_vector* vector, size_t index, size_t count);
bool shl_cordorV_erase_growth(shl_cordor_vector* vector, size_t index, size_t count, shl_cordor_growth growth);

bool shl_cordorV_remove_last(shl_cordor_vector* vector, void* out);
void* shl_cordorV_peek_last(shl_cordor_vector vector);
void* shl_cordorV_at(shl_cordor_vector vector, size_t index);

size_t shl_cordorV_len(shl_cordor_vector vector);
size_t shl_cordorV_capacity(shl_cordor_vector vector);
bool shl_cordorV_hollow(shl_cordor_vector vector);

typedef struct shl_cordor_stack {
	void* data;
	const size_t* length;
	const size_t* capacity;

	size_t elementSize;
	shl_cordor_growth growth;
} shl_cordor_stack;

shl_cordor_stack shl_cordorS_create(size_t elementSize, size_t size);
shl_cordor_stack shl_cordorS_copy(shl_cordor_stack stack, bool cap_is_len);
void shl_cordorS_free(shl_cordor_stack* stack);

bool shl_cordorS_reserve(shl_cordor_stack* stack, size_t capacity);
bool shl_cordorS_tighten(shl_cordor_stack* stack);
bool shl_cordorS_clear(shl_cordor_stack* stack, bool keepCapacity);

bool shl_cordorS_push(shl_cordor_stack* stack, const void* item);
bool shl_cordorS_push_growth(shl_cordor_stack* stack, const void* item, shl_cordor_growth growth);
bool shl_cordorS_pop(shl_cordor_stack* stack, void* out);
void* shl_cordorS_peek(shl_cordor_stack stack);
void* shl_cordorS_at(shl_cordor_stack stack, size_t index);

size_t shl_cordorS_len(shl_cordor_stack stack);
size_t shl_cordorS_capacity(shl_cordor_stack stack);
bool shl_cordorS_hollow(shl_cordor_stack stack);

typedef struct shl_cordor_queue {
	void* data;
	const size_t* length;
	const size_t* capacity;
	const size_t* head;

	size_t elementSize;
	shl_cordor_growth growth;
} shl_cordor_queue;

shl_cordor_queue shl_cordorQ_create(size_t elementSize, size_t size);
shl_cordor_queue shl_cordorQ_copy(shl_cordor_queue queue, bool cap_is_len);
void shl_cordorQ_free(shl_cordor_queue* queue);

bool shl_cordorQ_reserve(shl_cordor_queue* queue, size_t size);
bool shl_cordorQ_tighten(shl_cordor_queue* queue);
bool shl_cordorQ_clear(shl_cordor_queue* queue, bool keepCapacity);

bool shl_cordorQ_enqueue(shl_cordor_queue* queue, const void* item);
bool shl_cordorQ_enqueue_growth(shl_cordor_queue* queue, const void* item, shl_cordor_growth growth);
bool shl_cordorQ_dequeue(shl_cordor_queue* queue, void* out);
void* shl_cordorQ_peek_front(shl_cordor_queue queue);
void* shl_cordorQ_peek_back(shl_cordor_queue queue);
void* shl_cordorQ_at(shl_cordor_queue queue, size_t index);

size_t shl_cordorQ_len(shl_cordor_queue queue);
size_t shl_cordorQ_capacity(shl_cordor_queue queue);
bool shl_cordorQ_hollow(shl_cordor_queue queue);

typedef struct shl_cordor_deque {
	void* data;
	const size_t* length;
	const size_t* capacity;
	const size_t* head;

	size_t elementSize;
	shl_cordor_growth growth;
} shl_cordor_deque;

shl_cordor_deque shl_cordorDQ_create(size_t elementSize, size_t size);
shl_cordor_deque shl_cordorDQ_copy(shl_cordor_deque deque, bool cap_is_len);
void shl_cordorDQ_free(shl_cordor_deque* deque);

bool shl_cordorDQ_reserve(shl_cordor_deque* deque, size_t size);
bool shl_cordorDQ_tighten(shl_cordor_deque* deque);
bool shl_cordorDQ_clear(shl_cordor_deque* deque, bool keepCapacity);

bool shl_cordorDQ_append_front(shl_cordor_deque* deque, const void* item);
bool shl_cordorDQ_append_back(shl_cordor_deque* deque, const void* item);
bool shl_cordorDQ_append_front_growth(shl_cordor_deque* deque, const void* item, shl_cordor_growth growth);
bool shl_cordorDQ_append_back_growth(shl_cordor_deque* deque, const void* item, shl_cordor_growth growth);
bool shl_cordorDQ_remove_front(shl_cordor_deque* deque, void* out);
bool shl_cordorDQ_remove_back(shl_cordor_deque* deque, void* out);
void* shl_cordorDQ_peek_front(shl_cordor_deque deque);
void* shl_cordorDQ_peek_back(shl_cordor_deque deque);
void* shl_cordorDQ_at(shl_cordor_deque deque, size_t index);

size_t shl_cordorDQ_len(shl_cordor_deque deque);
size_t shl_cordorDQ_capacity(shl_cordor_deque deque);
bool shl_cordorDQ_hollow(shl_cordor_deque deque);

typedef struct shl_cordor_slist_node {
	void* item;
	struct shl_cordor_slist_node* next;
} shl_cordor_slist_node;

typedef struct shl_cordor_slist {
	shl_cordor_slist_node* head;
	shl_cordor_slist_node* tail;

	size_t length;
	size_t elementSize;
} shl_cordor_slist;

shl_cordor_slist shl_cordorSLL_create(size_t elementSize, size_t size);
void shl_cordorSLL_free(shl_cordor_slist* list);

bool shl_cordorSLL_prepend(shl_cordor_slist* list, const void* item);
bool shl_cordorSLL_append(shl_cordor_slist* list, const void* item);
bool shl_cordorSLL_insert(shl_cordor_slist* list, size_t index, const void* item);
bool shl_cordorSLL_remove_front(shl_cordor_slist* list, void* out);
bool shl_cordorSLL_remove_back(shl_cordor_slist* list, void* out);
bool shl_cordorSLL_erase(shl_cordor_slist* list, size_t index);
bool shl_cordorSLL_clear(shl_cordor_slist* list);

void* shl_cordorSLL_peek_front(shl_cordor_slist list);
void* shl_cordorSLL_peek_back(shl_cordor_slist list);
void* shl_cordorSLL_at(shl_cordor_slist list, size_t index);

size_t shl_cordorSLL_len(shl_cordor_slist list);
bool shl_cordorSLL_hollow(shl_cordor_slist list);

typedef struct shl_cordor_dlist_node {
	void* item;
	struct shl_cordor_dlist_node* prev;
	struct shl_cordor_dlist_node* next;
} shl_cordor_dlist_node;

typedef struct shl_cordor_dlist {
	shl_cordor_dlist_node* head;
	shl_cordor_dlist_node* tail;

	size_t length;
	size_t elementSize;
} shl_cordor_dlist;

shl_cordor_dlist shl_cordorDLL_create(size_t elementSize, size_t size);
void shl_cordorDLL_free(shl_cordor_dlist* list);

bool shl_cordorDLL_prepend(shl_cordor_dlist* list, const void* item);
bool shl_cordorDLL_append(shl_cordor_dlist* list, const void* item);
bool shl_cordorDLL_insert(shl_cordor_dlist* list, size_t index, const void* item);
bool shl_cordorDLL_remove_front(shl_cordor_dlist* list, void* out);
bool shl_cordorDLL_remove_back(shl_cordor_dlist* list, void* out);
bool shl_cordorDLL_erase(shl_cordor_dlist* list, size_t index);
bool shl_cordorDLL_clear(shl_cordor_dlist* list);
void shl_cordorDLL_reverse(shl_cordor_dlist* list);

void* shl_cordorDLL_peek_front(shl_cordor_dlist list);
void* shl_cordorDLL_peek_back(shl_cordor_dlist list);
void* shl_cordorDLL_at(shl_cordor_dlist list, size_t index);

size_t shl_cordorDLL_len(shl_cordor_dlist list);
bool shl_cordorDLL_hollow(shl_cordor_dlist list);

typedef struct shl_cordor_ring {
	void* data;
	const size_t* length;
	const size_t* capacity;
	const size_t* head;

	size_t elementSize;
} shl_cordor_ring;

shl_cordor_ring shl_cordorRB_create(size_t elementSize, size_t size);
void shl_cordorRB_free(shl_cordor_ring* ring);

bool shl_cordorRB_reserve(shl_cordor_ring* ring, size_t size);
bool shl_cordorRB_clear(shl_cordor_ring* ring);

bool shl_cordorRB_write(shl_cordor_ring* ring, const void* item);
bool shl_cordorRB_write_overwrite(shl_cordor_ring* ring, const void* item);
bool shl_cordorRB_read(shl_cordor_ring* ring, void* out);
void* shl_cordorRB_peek_front(shl_cordor_ring ring);
void* shl_cordorRB_peek_back(shl_cordor_ring ring);
void* shl_cordorRB_at(shl_cordor_ring ring, size_t index);

size_t shl_cordorRB_len(shl_cordor_ring ring);
size_t shl_cordorRB_capacity(shl_cordor_ring ring);
bool shl_cordorRB_hollow(shl_cordor_ring ring);
bool shl_cordorRB_full(shl_cordor_ring ring);

#ifdef __cplusplus
}
#endif

#ifdef SHL_CORDOR_IMPLEMENTATION

#endif

#endif
