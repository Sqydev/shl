#include "../shl_test.h"
#include "shl_string.h"

static void expect_string(shl_test_case* test, shl_string string,
	size_t length, size_t capacity, const char* contents) {
	SHL_TEST_EXPECT(test, string.data != NULL, "data is NULL");
	SHL_TEST_EXPECT(test, string.length != NULL, "length is NULL");
	SHL_TEST_EXPECT(test, string.capacity != NULL, "capacity is NULL");
	if(!string.data || !string.length || !string.capacity) { return; }

	SHL_TEST_EXPECT(test, *string.length == length, "length: expected %zu, got %zu", length, *string.length);
	SHL_TEST_EXPECT(test, *string.capacity == capacity, "capacity: expected %zu, got %zu", capacity, *string.capacity);
	SHL_TEST_EXPECT(test, strcmp(string.data, contents) == 0, "contents: expected \"%s\", got \"%s\"", contents, string.data);
}

static void test_create(shl_test_case* test) {
	shl_string string = shl_string_create("hello", NULL);
	expect_string(test, string, 5, 5, "hello");
	shl_string_free(&string);
}

static void test_strdup_full(shl_test_case* test) {
	shl_string source = shl_string_create("hello", NULL);
	shl_string copy = shl_string_strdup(source, false);
	SHL_TEST_EXPECT(test, copy.data != source.data, "copy shares data with source");
	expect_string(test, copy, 5, 5, "hello");
	shl_string_free(&copy);
	shl_string_free(&source);
}

static void test_strdup_exact(shl_test_case* test) {
	shl_string source = shl_string_create("hello", NULL);
	shl_string copy = shl_string_strdup(source, true);
	expect_string(test, copy, 5, 5, "hello");
	shl_string_free(&copy);
	shl_string_free(&source);
}

static void test_reserve(shl_test_case* test) {
	shl_string string = shl_string_create("hello", NULL);
	SHL_TEST_EXPECT(test, shl_string_reserve(&string, 16), "reserve(16) failed");
	expect_string(test, string, 5, 16, "hello");
	shl_string_free(&string);
}

static void test_tighten(shl_test_case* test) {
	shl_string string = shl_string_create("hello", NULL);
	SHL_TEST_EXPECT(test, shl_string_reserve(&string, 16), "reserve(16) failed");
	SHL_TEST_EXPECT(test, shl_string_tighten(&string), "tighten() failed");
	expect_string(test, string, 5, 5, "hello");
	shl_string_free(&string);
}

static void test_clear_keep(shl_test_case* test) {
	shl_string string = shl_string_create("hello", NULL);
	SHL_TEST_EXPECT(test, shl_string_clear(&string, true), "clear(keep) failed");
	expect_string(test, string, 0, 5, "");
	shl_string_free(&string);
}

static void test_clear_shrink(shl_test_case* test) {
	shl_string string = shl_string_create("hello", NULL);
	SHL_TEST_EXPECT(test, shl_string_clear(&string, false), "clear(shrink) failed");
	expect_string(test, string, 0, 0, "");
	shl_string_free(&string);
}

static void test_capped_create(shl_test_case* test) {
	size_t limit = 3;
	shl_string string = shl_string_create("abcdef", &limit);
	expect_string(test, string, 3, 3, "abc");
	shl_string_free(&string);
}

static void test_empty_create(shl_test_case* test) {
	size_t zero = 0;
	shl_string string = shl_string_create(NULL, &zero);
	expect_string(test, string, 0, 0, "");
	shl_string_free(&string);
}

static void test_empty_create_2(shl_test_case* test) {
	shl_string string = shl_string_create(NULL, NULL);

	SHL_TEST_EXPECT(test, string.data == NULL, "data should be NULL");
	SHL_TEST_EXPECT(test, string.length == NULL, "length should be NULL");
	SHL_TEST_EXPECT(test, string.capacity == NULL, "capacity should be NULL");

	shl_string_free(&string);

	SHL_TEST_EXPECT(test, string.data == NULL && string.length == NULL && string.capacity == NULL, "free() should keep empty string empty");
}

static void test_free(shl_test_case* test) {
	shl_string string = shl_string_create("hello", NULL);

	shl_string_free(&string);

	SHL_TEST_EXPECT(test, string.data == NULL && string.length == NULL && string.capacity == NULL, "free() should reset fields");
}

static void test_append(shl_test_case* test) {
	shl_string string = shl_string_create(NULL, NULL);

	SHL_TEST_EXPECT(test, string.data == NULL, "data should be NULL");
	SHL_TEST_EXPECT(test, string.length == NULL, "length should be NULL");
	SHL_TEST_EXPECT(test, string.capacity == NULL, "capacity should be NULL");

	shl_string_append(&string, "A", NULL, NULL);

	SHL_TEST_EXPECT(test, strcmp(string.data, "A") == 0, "data should be \"A\"");
	SHL_TEST_EXPECT(test, *string.length == 1, "length should be 1");
	SHL_TEST_EXPECT(test, *string.capacity == 1, "capacity should be 1");

	shl_string_append(&string, "QWE", NULL, NULL);

	SHL_TEST_EXPECT(test, strcmp(string.data, "AQWE") == 0, "data should be \"AQWE\"");
	SHL_TEST_EXPECT(test, *string.length == 4, "length should be 4");
	SHL_TEST_EXPECT(test, *string.capacity == 8, "capacity should be 8");
}

static void test_appendc(shl_test_case* test) {

}

static void test_appends(shl_test_case* test) {

}

int main(void) {
	shl_test_init();

	shl_test_run("create", test_create);
	shl_test_run("strdup full", test_strdup_full);
	shl_test_run("strdup exact", test_strdup_exact);
	shl_test_run("reserve", test_reserve);
	shl_test_run("tighten", test_tighten);
	shl_test_run("clear keep", test_clear_keep);
	shl_test_run("clear shrink", test_clear_shrink);
	shl_test_run("capped create", test_capped_create);
	shl_test_run("empty create", test_empty_create);
	shl_test_run("empty create 2", test_empty_create_2);
	shl_test_run("free", test_free);
	shl_test_run("append", test_append);
	shl_test_run("appendc", test_appendc);
	shl_test_run("appends", test_appends);

	return shl_test_summary("shl_string");
}
