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

#ifndef SHL_STRING_INCLUDED
#define SHL_STRING_INCLUDED

#include <stdbool.h>
#include <stddef.h>

#ifdef __cplusplus
extern "C" {
#endif

typedef enum shl_string_growth {
	SHL_STRING_GROW_LEAP,
	SHL_STRING_GROW_STEP,
} shl_string_growth;

#ifndef SHL_AUTO
	typedef size_t shl_size_t;
	#define SHL_AUTO ((size_t)-1)
#endif

typedef struct shl_string {
	char* data;

	const size_t* length;
	const size_t* capacity;

	shl_string_growth growth;
} shl_string;

shl_string shl_string_empty(void);

shl_string shl_string_create(const char* contents, shl_size_t capasity);
void shl_string_free(shl_string* string);

shl_string shl_string_duplicate(shl_string string, bool cap_is_len);

bool shl_string_reserve(shl_string* string, size_t size);
bool shl_string_reserve_objective(shl_string* string, size_t capasity);
bool shl_string_tighten(shl_string* string);
bool shl_string_clear(shl_string* string, bool keepCapacity);

bool shl_string_append(shl_string* string, const char* text, size_t size);
bool shl_string_appendc(shl_string* string, char character);
bool shl_string_appends(shl_string* string, shl_string source);

bool shl_string_append_growth(shl_string* string, const char* text, size_t size, shl_string_growth growth);
bool shl_string_appendc_growth(shl_string* string, char character, shl_string_growth growth);
bool shl_string_appends_growth(shl_string* string, shl_string source, shl_string_growth growth);

#ifdef __cplusplus
}
#endif

#ifdef SHL_STRING_IMPLEMENTATION

#include <errno.h>
#include <string.h>
#include <stdlib.h>

shl_string shl_string_empty(void) {
	shl_string empty = { NULL, NULL, NULL, SHL_STRING_GROW_LEAP };
	return empty;
}

shl_string shl_string_create(const char* contents, shl_size_t capasity) {
	shl_string string;

	size_t strer_cap = 0;
	if(contents) {
		if(capasity == SHL_AUTO) {
			strer_cap = strlen(contents) * sizeof(char);
		}
		else {
			strer_cap = capasity;
			size_t available = strlen(contents);
			if(strer_cap > available) { strer_cap = available; }
		}
	}
	size_t strer_len = strer_cap / sizeof(char);

	size_t* alloc = (size_t*)malloc(strer_cap + (2 * sizeof(size_t)) + sizeof(char));
	if(!alloc) { errno = ENOMEM; return shl_string_empty(); }
	
	string.data = (char*)alloc + (2 * sizeof(size_t));

	alloc[0] = strer_len; string.capacity = &alloc[0];
	alloc[1] = strer_len; string.length = &alloc[1];

	for(size_t i = 0; i < strer_len; i++) {
		string.data[i] = contents ? contents[i] : '\0';
	}
	string.data[strer_len] = '\0';

	string.growth = SHL_STRING_GROW_LEAP;

	return string;
}

void shl_string_free(shl_string* string) {
	if(!string || !string->capacity) { return; }

	free((void*)string->capacity);

	string->data = NULL;
	string->length = NULL;
	string->capacity = NULL;

	string->growth = SHL_STRING_GROW_LEAP;
}

shl_string shl_string_duplicate(shl_string string, bool cap_is_len) {
	if(!string.data || !string.capacity || !string.length || *string.length > *string.capacity) { errno = EINVAL; return shl_string_empty(); }

	size_t capacity = cap_is_len ? *string.length : *string.capacity;

	size_t* alloc = (size_t*)malloc(capacity + (2 * sizeof(size_t)) + sizeof(char));
	if(!alloc) { errno = ENOMEM; return shl_string_empty(); }

	char* alloStr = (char*)alloc + (2 * sizeof(size_t));
	memset(alloStr, '\0', capacity + 1);

	alloc[0] = capacity;
	alloc[1] = *string.length;

	for(size_t i = 0; i < *string.length; i++) {
		alloStr[i] = string.data[i];
	}
	alloStr[*string.length] = '\0';

	shl_string result;

	result.data = alloStr;
	result.length = &alloc[1];
	result.capacity = alloc;

	result.growth = string.growth;

	return result;
}

bool shl_string_reserve(shl_string* string, size_t size) {
	return shl_string_reserve_objective(string, *string->capacity + size);
}

bool shl_string_reserve_objective(shl_string* string, size_t capasity) {
	if(!string || !string->length || *string->length > capasity) { errno = EINVAL; return false; }

	size_t* alloc = realloc((size_t*)string->capacity, capasity + (2 * sizeof(size_t)) + sizeof(char));
	if(!alloc) { errno = ENOMEM; return false; }

	alloc[0] = capasity;

	string->data = (char*)alloc + (2 * sizeof(size_t));
	string->length = &alloc[1];
	string->capacity = alloc;

	return true;
}

bool shl_string_tighten(shl_string* string) {
	if(!string || !string->length) { errno = EINVAL; return false; }
	if(!string->capacity || *string->length == *string->capacity) { return true; }

	size_t length = *string->length;

	size_t* alloc = (size_t*)realloc((void*)string->capacity, length + (2 * sizeof(size_t)) + sizeof(char));
	if(!alloc) { errno = ENOMEM; return false; }

	alloc[0] = length;
	alloc[1] = length;

	string->data = (char*)alloc + (2 * sizeof(size_t));
	string->length = &alloc[1];
	string->capacity = alloc;

	return true;
}

bool shl_string_clear(shl_string* string, bool keepCapacity) {
	if(!string) { errno = EINVAL; return false; }
	if(!string->capacity) { return true; }

	if(!keepCapacity) {
		size_t* alloc = (size_t*)realloc((void*)string->capacity, (2 * sizeof(size_t)) + sizeof(char));
		if(!alloc) { errno = ENOMEM; return false; }
		alloc[0] = 0;
		alloc[1] = 0;

		string->data = (char*)alloc + (2 * sizeof(size_t));
		string->length = &alloc[1];
		string->capacity = alloc;
	}
	else {
		if(!string->data) {
			errno = EINVAL;
			return false;
		}
		*(size_t*)string->length = 0;
	}

	string->data[0] = '\0';

	return true;
}

bool shl_string_append(shl_string* string, const char* text, size_t size) { return shl_string_append_growth(string, text, size, string->growth); }
bool shl_string_appendc(shl_string* string, char character) { return shl_string_appendc_growth(string, character, string->growth); }
bool shl_string_appends(shl_string* string, shl_string source) { return shl_string_appends_growth(string, source, string->growth); }

bool shl_string_append_growth(shl_string* string, const char* text, shl_size_t size, shl_string_growth growth) {
	if(!string || !text || !string->capacity || !string->length) { errno = EINVAL; return false; }

	size_t sizer = size == SHL_AUTO ? strlen(text) : size;

	if(sizer + *string->length > *string->capacity) {
		size_t new_cap = 0;
		
		switch(growth) {
			case SHL_STRING_GROW_STEP: {
				new_cap = *string->capacity + sizer;
				break;
			}
			case SHL_STRING_GROW_LEAP: {
				new_cap = *string->capacity != 0 ? (*string->capacity + sizer) * 2 : sizer;
				break;
			}
		}

		if(!shl_string_reserve(string, new_cap)) {
			return false;
		}
	}

	size_t i = 0;
	while(i < sizer) {
		string->data[i + *string->length] = text[i];
		i++;
	}
	*(size_t*)string->length = *string->length + i;
	string->data[*string->length] = '\0';
	
	return true;
}

bool shl_string_appendc_growth(shl_string* string, char character, shl_string_growth growth) {
	if(!string || !string->capacity || !string->length) { errno = EINVAL; return false; }

	if(*string->length + 1 > *string->capacity) {
		size_t new_cap = 0;
		
		switch(growth) {
			case SHL_STRING_GROW_STEP: {
				new_cap = *string->capacity + 1;
				break;
			}
			case SHL_STRING_GROW_LEAP: {
				new_cap = *string->capacity != 0 ? *string->capacity * 2 : 1;
				break;
			}
		}

		if(!shl_string_reserve(string, new_cap)) {
			return false;
		}
	}

	string->data[*string->length] = character;
	*(size_t*)string->length = *string->length + 1;
	string->data[*string->length] = '\0';
	
	return true;
}

bool shl_string_appends_growth(shl_string* string, shl_string source, shl_string_growth growth) {
	if(!shl_string_append_growth(string, source.data, source.length ? *source.length : SHL_AUTO, growth)) { return false; }
	return true;
}

#endif

#endif
