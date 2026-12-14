#ifndef SHL_TEST_H_INCLUDED
#define SHL_TEST_H_INCLUDED

#ifndef _POSIX_C_SOURCE
#define _POSIX_C_SOURCE 200809L
#endif

#include <stdbool.h>
#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

#define SHL_TEST_RESET "\033[0m"
#define SHL_TEST_BOLD  "\033[1m"
#define SHL_TEST_DIM   "\033[2m"
#define SHL_TEST_GREEN "\033[32m"
#define SHL_TEST_RED   "\033[31m"

typedef struct shl_test_case {
	const char* name;
	size_t passed;
	size_t failed;
} shl_test_case;

typedef void (*shl_test_fn)(shl_test_case*);

static size_t shl_test_total_passed = 0;
static size_t shl_test_total_failed = 0;
static bool shl_test_color = false;

static const char* shl_test_color_code(const char* code) {
	return shl_test_color ? code : "";
}

static void shl_test_init(void) {
	const char* setting = getenv("SHL_TEST_COLOR");
	shl_test_color = setting ? strcmp(setting, "0") != 0 : isatty(STDOUT_FILENO);
}

static void shl_test_expect(shl_test_case* test, bool ok, const char* detail) {
	if(ok) {
		test->passed++;
		return;
	}

	test->failed++;
	if(detail) {
		printf("%s  - %s%s\n", shl_test_color_code(SHL_TEST_RED), detail, shl_test_color_code(SHL_TEST_RESET));
	}
}

#define SHL_TEST_EXPECT(test, condition, ...) do { \
	bool shl_test_ok__ = (condition); \
	char shl_test_detail__[192]; \
	if(!shl_test_ok__) { snprintf(shl_test_detail__, sizeof(shl_test_detail__), __VA_ARGS__); } \
	shl_test_expect(test, shl_test_ok__, shl_test_ok__ ? NULL : shl_test_detail__); \
} while(0)

static void shl_test_run(const char* name, shl_test_fn fn) {
	shl_test_case test = { name, 0, 0 };
	fn(&test);

	bool ok = test.failed == 0;
	printf("%s[%s]%s %-18s %zu/%zu\n", shl_test_color_code(ok ? SHL_TEST_GREEN : SHL_TEST_RED), ok ? " OK " : "FAIL", shl_test_color_code(SHL_TEST_RESET), test.name, test.passed, test.passed + test.failed);

	shl_test_total_passed += test.passed;
	shl_test_total_failed += test.failed;
}

static int shl_test_summary(const char* name) {
	printf("%s------------------------------%s\n", shl_test_color_code(SHL_TEST_DIM), shl_test_color_code(SHL_TEST_RESET));

	printf("%s%s%s: %s%zu passed%s, %s%zu failed%s\n",
		shl_test_color_code(SHL_TEST_BOLD), name, shl_test_color_code(SHL_TEST_RESET),
		shl_test_color_code(SHL_TEST_GREEN), shl_test_total_passed, shl_test_color_code(SHL_TEST_RESET),
		shl_test_total_failed ? shl_test_color_code(SHL_TEST_RED) : shl_test_color_code(SHL_TEST_RESET),
		shl_test_total_failed, shl_test_color_code(SHL_TEST_RESET));

	printf("%s%s%s\n",
		shl_test_total_failed ? shl_test_color_code(SHL_TEST_RED) : shl_test_color_code(SHL_TEST_GREEN),
		shl_test_total_failed ? "TESTS FAILED" : "ALL TESTS PASSED",
		shl_test_color_code(SHL_TEST_RESET));

	return shl_test_total_failed != 0;
}

#endif
