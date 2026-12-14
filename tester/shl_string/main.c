#include "../shl_test.h"
#include "shl_string.h"

#include <string.h>

static void test_empty(shl_test_case* test) {
	shl_string s = shl_string_empty();

	SHL_TEST_EXPECT(test, s.data == NULL, "empty data should be NULL");
	SHL_TEST_EXPECT(test, s.length == NULL, "empty length should be NULL");
	SHL_TEST_EXPECT(test, s.capacity == NULL, "empty capacity should be NULL");
	SHL_TEST_EXPECT(test, s.growth == SHL_STRING_GROW_LEAP, "default growth should be LEAP");
}

static void test_create_auto(shl_test_case* test) {
	shl_string s = shl_string_create("hello", SHL_AUTO);

	SHL_TEST_EXPECT(test, s.data != NULL, "data should not be NULL");
	SHL_TEST_EXPECT(test, s.length != NULL && *s.length == 5, "length should be 5");
	SHL_TEST_EXPECT(test, s.capacity != NULL && *s.capacity == 5, "capacity should be 5");
	SHL_TEST_EXPECT(test, strcmp(s.data, "hello") == 0, "content should be \"hello\"");

	shl_string_free(&s);

	SHL_TEST_EXPECT(test, s.data == NULL && s.length == NULL && s.capacity == NULL, "free should clear pointers");
}

static void test_append(shl_test_case* test) {
	shl_string s = shl_string_create("hi", SHL_AUTO);
	bool ok = shl_string_append(&s, " there", SHL_AUTO);

	SHL_TEST_EXPECT(test, ok, "append should succeed");
	SHL_TEST_EXPECT(test, s.length && *s.length == 8, "length should be 8");
	SHL_TEST_EXPECT(test, strcmp(s.data, "hi there") == 0, "content should be \"hi there\"");

	shl_string_free(&s);
}

static void test_appendc(shl_test_case* test) {
	shl_string s = shl_string_create("ab", SHL_AUTO);

	SHL_TEST_EXPECT(test, shl_string_appendc(&s, 'c'), "appendc should succeed");
	SHL_TEST_EXPECT(test, s.length && *s.length == 3, "length should be 3");
	SHL_TEST_EXPECT(test, strcmp(s.data, "abc") == 0, "content should be \"abc\"");

	shl_string_free(&s);
}

static void test_appends(shl_test_case* test) {
	shl_string a = shl_string_create("foo", SHL_AUTO);
	shl_string b = shl_string_create("bar", SHL_AUTO);

	SHL_TEST_EXPECT(test, shl_string_appends(&a, b), "appends should succeed");
	SHL_TEST_EXPECT(test, a.length && *a.length == 6, "length should be 6");
	SHL_TEST_EXPECT(test, strcmp(a.data, "foobar") == 0, "content should be \"foobar\"");

	shl_string_free(&a);
	shl_string_free(&b);
}

static void test_duplicate(shl_test_case* test) {
	shl_string s = shl_string_create("dup", SHL_AUTO);
	shl_string d = shl_string_duplicate(s, true);

	SHL_TEST_EXPECT(test, d.data != NULL, "duplicate data should not be NULL");
	SHL_TEST_EXPECT(test, d.length && *d.length == 3, "duplicate length should be 3");
	SHL_TEST_EXPECT(test, d.capacity && *d.capacity == 3, "duplicate cap should equal len when cap_is_len=true");
	SHL_TEST_EXPECT(test, strcmp(d.data, "dup") == 0, "duplicate content should match");
	SHL_TEST_EXPECT(test, d.data != s.data, "duplicate should be a different buffer");

	shl_string_free(&d);
	shl_string_free(&s);
}

static void test_reserve_and_tighten(shl_test_case* test) {
	shl_string s = shl_string_create("abc", SHL_AUTO);

	SHL_TEST_EXPECT(test, shl_string_reserve(&s, 4), "reserve should succeed");
	SHL_TEST_EXPECT(test, s.capacity && *s.capacity == 7, "capacity should grow by reserve amount");
	SHL_TEST_EXPECT(test, s.length && *s.length == 3, "length should remain 3 after reserve");
	SHL_TEST_EXPECT(test, strcmp(s.data, "abc") == 0, "content should remain after reserve");

	SHL_TEST_EXPECT(test, shl_string_reserve_objective(&s, 16), "reserve_objective should succeed");
	SHL_TEST_EXPECT(test, s.capacity && *s.capacity == 16, "capacity should be 16");
	SHL_TEST_EXPECT(test, s.length && *s.length == 3, "length should remain 3");
	SHL_TEST_EXPECT(test, strcmp(s.data, "abc") == 0, "content should remain");
	SHL_TEST_EXPECT(test, shl_string_tighten(&s), "tighten should succeed");
	SHL_TEST_EXPECT(test, s.capacity && *s.capacity == 3, "capacity should tighten to length");

	shl_string_free(&s);
}

static void test_clear(shl_test_case* test) {
	shl_string s = shl_string_create("data", SHL_AUTO);
	size_t old_cap = s.capacity ? *s.capacity : 0;

	SHL_TEST_EXPECT(test, shl_string_clear(&s, true), "clear keepCapacity should succeed");
	SHL_TEST_EXPECT(test, s.length && *s.length == 0, "length should be 0");
	SHL_TEST_EXPECT(test, s.capacity && *s.capacity == old_cap, "capacity should be kept");
	SHL_TEST_EXPECT(test, s.data && s.data[0] == '\0', "data should be empty string");

	SHL_TEST_EXPECT(test, shl_string_clear(&s, false), "clear drop capacity should succeed");
	SHL_TEST_EXPECT(test, s.length && *s.length == 0, "length should be 0 after drop");
	SHL_TEST_EXPECT(test, s.capacity && *s.capacity == 0, "capacity should be 0 after drop");

	shl_string_free(&s);
}

static void test_growth_modes(shl_test_case* test) {
	shl_string a = shl_string_create("", SHL_AUTO);
	a.growth = SHL_STRING_GROW_STEP;

	SHL_TEST_EXPECT(test, shl_string_append(&a, "one", SHL_AUTO), "step append should succeed");
	SHL_TEST_EXPECT(test, shl_string_appendc(&a, '!'), "step appendc should succeed");
	SHL_TEST_EXPECT(test, strcmp(a.data, "one!") == 0, "step content should match");

	shl_string_free(&a);

	shl_string b = shl_string_create("", SHL_AUTO);
	b.growth = SHL_STRING_GROW_LEAP;

	SHL_TEST_EXPECT(test, shl_string_append(&b, "two", SHL_AUTO), "leap append should succeed");
	SHL_TEST_EXPECT(test, strcmp(b.data, "two") == 0, "leap content should match");

	shl_string_free(&b);
}

int main(void) {
	shl_test_init();

	shl_test_run("empty", test_empty);
	shl_test_run("create auto", test_create_auto);
	shl_test_run("append", test_append);
	shl_test_run("appendc", test_appendc);
	shl_test_run("appends", test_appends);
	shl_test_run("duplicate", test_duplicate);
	shl_test_run("reserve/tighten", test_reserve_and_tighten);
	shl_test_run("clear", test_clear);
	shl_test_run("growth modes", test_growth_modes);

	return shl_test_summary("shl_string");
}
