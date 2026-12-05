#include "../shl_test.h"
#include "shl_string.h"
#include <stdio.h>

static void expect_string(shl_test_case* test, shl_string string, size_t length, size_t capacity, const char* contents) {
	SHL_TEST_EXPECT(test, string.data != NULL, "data is NULL");
	SHL_TEST_EXPECT(test, string.length != NULL, "length is NULL");
	SHL_TEST_EXPECT(test, string.capacity != NULL, "capacity is NULL");
	if(!string.data || !string.length || !string.capacity) { return; }

	SHL_TEST_EXPECT(test, *string.length == length, "length: expected %zu, got %zu", length, *string.length);
	SHL_TEST_EXPECT(test, *string.capacity == capacity, "capacity: expected %zu, got %zu", capacity, *string.capacity);
	SHL_TEST_EXPECT(test, strcmp(string.data, contents) == 0, "contents: expected \"%s\", got \"%s\"", contents, string.data);
}

static void test_create(shl_test_case* test) {
	shl_string string = shl_string_create("hello", SHL_STRING_AUTO);

	expect_string(test, string, 5, 5, "hello");

	shl_string_free(&string);
}

static void test_strdup_full(shl_test_case* test) {
	shl_string source = shl_string_create("hello", SHL_STRING_AUTO);

	shl_string copy = shl_string_strdup(source, false);

	SHL_TEST_EXPECT(test, copy.data != source.data, "copy shares data with source");
	expect_string(test, copy, 5, 5, "hello");

	shl_string_free(&copy);
	shl_string_free(&source);
}

static void test_strdup_exact(shl_test_case* test) {
	shl_string source = shl_string_create("hello", SHL_STRING_AUTO);

	shl_string copy = shl_string_strdup(source, true);

	expect_string(test, copy, 5, 5, "hello");

	shl_string_free(&copy);
	shl_string_free(&source);
}

static void test_reserve(shl_test_case* test) {
	shl_string string = shl_string_create("hello", SHL_STRING_AUTO);

	SHL_TEST_EXPECT(test, shl_string_reserve(&string, 16), "reserve(16) failed");
	expect_string(test, string, 5, 16, "hello");

	shl_string_free(&string);
}

static void test_tighten(shl_test_case* test) {
	shl_string string = shl_string_create("hello", SHL_STRING_AUTO);

	SHL_TEST_EXPECT(test, shl_string_reserve(&string, 16), "reserve(16) failed");
	SHL_TEST_EXPECT(test, shl_string_tighten(&string), "tighten() failed");

	expect_string(test, string, 5, 5, "hello");

	shl_string_free(&string);
}

static void test_clear_keep(shl_test_case* test) {
	shl_string string = shl_string_create("hello", SHL_STRING_AUTO);

	SHL_TEST_EXPECT(test, shl_string_clear(&string, true), "clear(keep) failed");
	expect_string(test, string, 0, 5, "");

	shl_string_free(&string);
}

static void test_clear_shrink(shl_test_case* test) {
	shl_string string = shl_string_create("hello", SHL_STRING_AUTO);

	SHL_TEST_EXPECT(test, shl_string_clear(&string, false), "clear(shrink) failed");
	expect_string(test, string, 0, 0, "");

	shl_string_free(&string);
}

static void test_capped_create(shl_test_case* test) {
	shl_string string = shl_string_create("abcdef", 3);

	expect_string(test, string, 3, 3, "abc");

	shl_string_free(&string);
}

static void test_empty_create(shl_test_case* test) {
	shl_string string = shl_string_create(NULL, 0);

	expect_string(test, string, 0, 0, "");

	shl_string_free(&string);
}

static void test_empty_create_2(shl_test_case* test) {
	shl_string string = shl_string_create(NULL, SHL_STRING_AUTO);

	expect_string(test, string, 0, 0, "");

	shl_string_free(&string);
}

static void test_free(shl_test_case* test) {
	shl_string string = shl_string_create("hello", SHL_STRING_AUTO);

	shl_string_free(&string);

	SHL_TEST_EXPECT(test, string.data == NULL && string.length == NULL && string.capacity == NULL, "free() should reset fields");

	shl_string_free(&string);
	shl_string_free(NULL);
}

static void test_append(shl_test_case* test) {
	shl_string string = shl_string_create(NULL, SHL_STRING_AUTO);
	expect_string(test, string, 0, 0, "");

	SHL_TEST_EXPECT(test, shl_string_append(&string, "A", SHL_STRING_AUTO), "shl_string_append returned false");

	SHL_TEST_EXPECT(test, strcmp(string.data, "A") == 0, "data should be \"A\"");
	SHL_TEST_EXPECT(test, *string.length == 1, "length should be 1");
	SHL_TEST_EXPECT(test, *string.capacity == 1, "capacity should be 1");

	SHL_TEST_EXPECT(test, shl_string_append(&string, "QWE", SHL_STRING_AUTO), "shl_string_append returned false");

	SHL_TEST_EXPECT(test, strcmp(string.data, "AQWE") == 0, "data should be \"AQWE\"");
	SHL_TEST_EXPECT(test, *string.length == 4, "length should be 4");
	SHL_TEST_EXPECT(test, *string.capacity == 8, "capacity should be 8");

	shl_string_free(&string);
}

static void test_appendc(shl_test_case* test) {
	shl_string string = shl_string_create("hi", SHL_STRING_AUTO);

	SHL_TEST_EXPECT(test, shl_string_appendc(&string, '!'), "appendc failed");
	expect_string(test, string, 3, 4, "hi!");

	shl_string_free(&string);
}

static void test_appends(shl_test_case* test) {
	shl_string a = shl_string_create("hello", SHL_STRING_AUTO);
	shl_string b = shl_string_create(" world", SHL_STRING_AUTO);

	SHL_TEST_EXPECT(test, shl_string_appends(&a, b), "appends failed");
	expect_string(test, a, 11, 22, "hello world");

	shl_string_free(&a);
	shl_string_free(&b);
}

static void test_insert(shl_test_case* test) {
	shl_string string = shl_string_create("hllo", SHL_STRING_AUTO);

	SHL_TEST_EXPECT(test, shl_string_insert(&string, 1, "e", SHL_STRING_AUTO), "insert failed");
	expect_string(test, string, 5, 10, "hello");

	shl_string_free(&string);
}

static void test_scrub(shl_test_case* test) {
	shl_string string = shl_string_create("heXXllo", SHL_STRING_AUTO);

	SHL_TEST_EXPECT(test, shl_string_scrub(&string, 2, 2), "scrub failed");
	expect_string(test, string, 5, 7, "hello");

	shl_string_free(&string);
}

static void test_compare_family(shl_test_case* test) {
	shl_string a = shl_string_create("hello", SHL_STRING_AUTO);
	shl_string b = shl_string_create("hello", SHL_STRING_AUTO);
	shl_string c = shl_string_create("hell", SHL_STRING_AUTO);

	SHL_TEST_EXPECT(test, shl_string_equals(a, "hello"), "equals should be true");
	SHL_TEST_EXPECT(test, !shl_string_equals(a, "nope"), "equals should be false");
	SHL_TEST_EXPECT(test, shl_string_holds(a, "ell"), "holds should be true");
	SHL_TEST_EXPECT(test, !shl_string_holds(a, "xyz"), "holds should be false");
	SHL_TEST_EXPECT(test, shl_string_compares(a, b), "compares should be true");
	SHL_TEST_EXPECT(test, !shl_string_compares(a, c), "compares should be false");
	SHL_TEST_EXPECT(test, shl_string_begins(a, "he"), "begins should be true");
	SHL_TEST_EXPECT(test, !shl_string_begins(a, "lo"), "begins should be false");
	SHL_TEST_EXPECT(test, shl_string_closes(a, "lo"), "closes should be true");
	SHL_TEST_EXPECT(test, !shl_string_closes(a, "he"), "closes should be false");
	SHL_TEST_EXPECT(test, shl_string_compare(a, "hello") == 0, "compare should be 0");

	shl_string_free(&a);
	shl_string_free(&b);
	shl_string_free(&c);
}

static void test_cstr_hollow(shl_test_case* test) {
	shl_string s = shl_string_create("abc", SHL_STRING_AUTO);
	shl_string e = shl_string_create(NULL, 0);

	SHL_TEST_EXPECT(test, shl_string_cstr(s) == s.data, "cstr should return data");
	SHL_TEST_EXPECT(test, !shl_string_hollow(s), "non-empty should not be hollow");
	SHL_TEST_EXPECT(test, shl_string_hollow(e), "empty should be hollow");

	shl_string_free(&s);
	shl_string_free(&e);
}

static void test_set(shl_test_case* test) {
	shl_string s = shl_string_create("hello", SHL_STRING_AUTO);

	SHL_TEST_EXPECT(test, shl_string_reserve(&s, 16), "reserve failed");
	SHL_TEST_EXPECT(test, shl_string_set(&s, "yo", SHL_STRING_AUTO, true), "set keep failed");

	expect_string(test, s, 2, 16, "yo");

	SHL_TEST_EXPECT(test, shl_string_set(&s, "longer text", SHL_STRING_AUTO, false), "set shrink/grow failed");

	expect_string(test, s, 11, 11, "longer text");

	shl_string_free(&s);
}

static void test_case_ops(shl_test_case* test) {
	shl_string s = shl_string_create("HeLLo 123", SHL_STRING_AUTO);

	shl_string_raise(&s);

	expect_string(test, s, 9, 9, "HELLO 123");

	shl_string_lower(&s);

	expect_string(test, s, 9, 9, "hello 123");

	shl_string_free(&s);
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
	shl_test_run("insert", test_insert);
	shl_test_run("scrub", test_scrub);
	shl_test_run("compare family", test_compare_family);
	shl_test_run("cstr hollow", test_cstr_hollow);
	shl_test_run("set", test_set);
	shl_test_run("case ops", test_case_ops);

	return shl_test_summary("shl_string");
}
