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

#ifndef SHL_TOKEN_INCLUDED
#define SHL_TOKEN_INCLUDED

#include <stdbool.h>
#include <stddef.h>
#include <stdio.h>

#ifdef __cplusplus
extern "C" {
#endif

#ifndef SHL_MACROS_DEFINED
	#define SHL_MACROS_DEFINED

	typedef size_t shl_size_t;
	#define SHL_AUTO ((size_t)-1)
	#define SHL_ERROR ((size_t)-2)
#endif


typedef struct shl_tokens {
	char** items;

	// You propably don't want to chainge it but if youe really need to then just cast it to size_t*
	const size_t* count;
} shl_tokens;

typedef struct shl_token_opts {
	size_t size; // If 0 then the lib count BUT ONLY if it's null terminated, if not, there will be segv

	char nullTerminatorIn; // Null term, if you have to chainge it or something.
	char nullTerminatorOut; // The output will be terminated with this null term

	char separator;

	bool quotes;
	char quetesChar;
	bool quouteEscape; // The thing that safes "\""
	char quouteEscapeChar;
	bool keepQuotes;
} shl_token_opts;

shl_token_opts shl_token_get_defaults(void);
shl_tokens shl_token_tokenise(const char* tokenise, const shl_token_opts* opts);
shl_tokens shl_token_ftokenise(FILE* file, const shl_token_opts* opts);
void shl_token_free(shl_tokens tokens);
size_t shl_token_toklen(shl_tokens tokens, size_t index);

#ifdef __cplusplus
}
#endif

#ifdef SHL_TOKEN_IMPLEMENTATION

#include <string.h>
#include <stdint.h>
#include <stdlib.h>

shl_token_opts shl_token_get_defaults(void) {
	shl_token_opts opts;

	opts.size = 0;

	opts.nullTerminatorIn = '\0';
	opts.nullTerminatorOut = '\0';

	opts.separator = ' ';

	opts.quotes = true;
	opts.quetesChar = '"';
	opts.quouteEscape = true;
	opts.quouteEscapeChar = '\\';
	opts.keepQuotes = true;

	return opts;
}

typedef struct shl_token_state {
	const shl_token_opts* opts;

	size_t count;
	size_t tokenLen;
	size_t written;

	bool inToken;
	bool quoted;
} shl_token_state;

shl_tokens shl_token_tokenise(const char* tokenise, const shl_token_opts* opts) {
	if(!tokenise || !opts) {
		return (shl_tokens){ NULL, NULL };
	}

	size_t scanLen = opts->size;
	if(scanLen == 0) {
		const char* terminator = strchr(tokenise, opts->nullTerminatorIn);
		scanLen = terminator ? (size_t)(terminator - tokenise) : strlen(tokenise);
	}
	else if(opts->nullTerminatorIn != '\0') {
		const char* terminator = (const char*)memchr(tokenise, opts->nullTerminatorIn, scanLen);
		if(terminator) { scanLen = (size_t)(terminator - tokenise); }
	}

	shl_token_state countState = { opts, 0, 0, 0, false, false };
	size_t i = 0;
	while(i < scanLen) {
		bool hasNext = i + 1 < scanLen;
		char c = tokenise[i];
		char next = hasNext ? tokenise[i + 1] : '\0';
		size_t step = 1;

		if(opts->quouteEscape && c == opts->quouteEscapeChar && hasNext && (next == opts->quetesChar || next == opts->quouteEscapeChar)) {
			if(!countState.quoted && next == opts->separator) {
				if(countState.inToken) {
					countState.written++;
					countState.count++;
					countState.inToken = false;
					countState.tokenLen = 0;
				}
			}
			else {
				if(!countState.inToken) { countState.inToken = true; }
				countState.written++;
				countState.tokenLen++;
			}
			step = 2;
		}
		else if(opts->quotes && c == opts->quetesChar) {
			if(!countState.inToken) { countState.inToken = true; }
			countState.quoted = !countState.quoted;
			if(opts->keepQuotes) {
				countState.written++;
				countState.tokenLen++;
			}
		}
		else if(!countState.quoted && c == opts->separator) {
			if(countState.inToken) {
				countState.written++;
				countState.count++;
				countState.inToken = false;
				countState.tokenLen = 0;
			}
		}
		else {
			if(!countState.inToken) { countState.inToken = true; }
			countState.written++;
			countState.tokenLen++;
		}

		i += step;
	}
	if(countState.inToken) {
		countState.written++;
		countState.count++;
		countState.inToken = false;
		countState.tokenLen = 0;
	}

	if(countState.count > (SIZE_MAX - sizeof(size_t)) / sizeof(size_t)) { return (shl_tokens){ NULL, NULL }; }

	size_t metadataSize = (countState.count + 1) * sizeof(size_t);

	if(metadataSize > SIZE_MAX - countState.written) { return (shl_tokens){ NULL, NULL }; }

	size_t dataOffset = metadataSize + countState.written;

	if(countState.count > (SIZE_MAX - dataOffset) / sizeof(char*)) { return (shl_tokens){ NULL, NULL }; }

	size_t tokPtrSize = countState.count * sizeof(char*);

	size_t alloc_size = dataOffset + tokPtrSize;

	void* alloc = malloc(alloc_size);
	if(!alloc) { return (shl_tokens){ NULL, NULL }; }

	size_t* metaTokens = (size_t*)alloc;
	char** tokPtrrs = (char**)((char*)alloc + metadataSize);
	char* tokenst = (char*)alloc + metadataSize + tokPtrSize;

	metaTokens[0] = countState.count;

	shl_token_state writeState = { opts, 0, 0, 0, false, false };
	i = 0;
	while(i < scanLen) {
		bool hasNext = i + 1 < scanLen;
		char c = tokenise[i];
		char next = hasNext ? tokenise[i + 1] : '\0';
		size_t step = 1;

		if(opts->quouteEscape && c == opts->quouteEscapeChar && hasNext && (next == opts->quetesChar || next == opts->quouteEscapeChar)) {
			if(!writeState.quoted && next == opts->separator) {
				if(writeState.inToken) {
					tokenst[writeState.written] = opts->nullTerminatorOut;
					writeState.written++;
					metaTokens[writeState.count + 1] = writeState.tokenLen;
					writeState.count++;
					writeState.inToken = false;
					writeState.tokenLen = 0;
				}
			}
			else {
				if(!writeState.inToken) {
					tokPtrrs[writeState.count] = tokenst + writeState.written;
					writeState.inToken = true;
				}
				tokenst[writeState.written] = next;
				writeState.written++;
				writeState.tokenLen++;
			}
			step = 2;
		}
		else if(opts->quotes && c == opts->quetesChar) {
			if(!writeState.inToken) {
				tokPtrrs[writeState.count] = tokenst + writeState.written;
				writeState.inToken = true;
			}
			writeState.quoted = !writeState.quoted;
			if(opts->keepQuotes) {
				tokenst[writeState.written] = c;
				writeState.written++;
				writeState.tokenLen++;
			}
		}
		else if(!writeState.quoted && c == opts->separator) {
			if(writeState.inToken) {
				tokenst[writeState.written] = opts->nullTerminatorOut;
				writeState.written++;
				metaTokens[writeState.count + 1] = writeState.tokenLen;
				writeState.count++;
				writeState.inToken = false;
				writeState.tokenLen = 0;
			}
		}
		else {
			if(!writeState.inToken) {
				tokPtrrs[writeState.count] = tokenst + writeState.written;
				writeState.inToken = true;
			}
			tokenst[writeState.written] = c;
			writeState.written++;
			writeState.tokenLen++;
		}

		i += step;
	}
	if(writeState.inToken) {
		tokenst[writeState.written] = opts->nullTerminatorOut;
		writeState.written++;
		metaTokens[writeState.count + 1] = writeState.tokenLen;
		writeState.count++;
		writeState.inToken = false;
		writeState.tokenLen = 0;
	}

	shl_tokens result;
	result.items = tokPtrrs;
	result.count = metaTokens;
	return result;
}

shl_tokens shl_token_ftokenise(FILE* file, const shl_token_opts* opts) {
	if(!file || !opts) {
		return (shl_tokens){ NULL, NULL };
	}

	size_t limit = opts->size ? opts->size : SIZE_MAX;
	size_t capacity = 64 * 1024;
	if(capacity > limit) { capacity = limit; }
	size_t size = 0;

	char* buffer = malloc(capacity + 1);
	if(!buffer) {
		return (shl_tokens){ NULL, NULL };
	}

	while(size < limit) {
		if(size == capacity) {
			if(capacity >= SIZE_MAX / 2) { break; }

			size_t newCapacity = capacity * 2;
			if(newCapacity > limit) { newCapacity = limit; }
			char* tmp = realloc(buffer, newCapacity + 1);
			if(!tmp) {
				free(buffer);
				return (shl_tokens){ NULL, NULL };
			}

			buffer = tmp;
			capacity = newCapacity;
		}

		size_t requested = capacity - size;
		size_t read = fread(buffer + size, 1, requested, file);
		size += read;

		if(ferror(file)) {
			free(buffer);
			return (shl_tokens){ NULL, NULL };
		}

		if(read < requested) {
			break;
		}
	}

	buffer[size] = '\0';

	const char* terminator = (const char*)memchr(buffer, opts->nullTerminatorIn, size);
	if(terminator) { size = (size_t)(terminator - buffer); }

	shl_token_opts fileOpts = *opts;
	fileOpts.size = size;

	shl_tokens tokens = shl_token_tokenise(buffer, &fileOpts);

	free(buffer);

	return tokens;
}

void shl_token_free(shl_tokens tokens) {
	free((void*)tokens.count);
}

size_t shl_token_toklen(shl_tokens tokens, size_t index) {
	if(!tokens.count || index >= tokens.count[0]) { return 0; }
	return tokens.count[index + 1];
}

#endif

#endif
