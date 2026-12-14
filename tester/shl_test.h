#ifndef SHL_TEST_H_INCLUDED
#define SHL_TEST_H_INCLUDED

#include <stddef.h>
#include <stdio.h>

static size_t shl_test_failed = 0;

#define SHL_EXPECT(condition) do { \
	if(!(condition)) { \
		shl_test_failed++; \
		fprintf(stderr, "%s:%d: SHL_EXPECT(%s) failed\n", __FILE__, __LINE__, #condition); \
	} \
} while(0)

static int shl_test_summary(const char* name) {
	if(shl_test_failed != 0) {
		fprintf(stderr, "%s: %zu failed\n", name, shl_test_failed);
		return 1;
	}

	printf("%s: passed\n", name);
	return 0;
}

#endif
