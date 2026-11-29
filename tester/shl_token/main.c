#include "../shl_test.h"
#include "shl_token.h"

static void check_tokens(shl_test_case* test, const char* input,
	const shl_token_opts* opts, const char* const* expected, size_t count) {
	shl_tokens tokens = shl_token_tokenise(input, opts);
	SHL_TEST_EXPECT(test, tokens.count != NULL, "count metadata is NULL");
	if(!tokens.count) {
		shl_token_free(tokens);
		return;
	}

	SHL_TEST_EXPECT(test, *tokens.count == count, "token count: expected %zu, got %zu", count, *tokens.count);
	if(*tokens.count != count) {
		shl_token_free(tokens);
		return;
	}

	for(size_t i = 0; i < count; i++) {
		size_t wanted = strlen(expected[i]);
		size_t got = shl_token_toklen(tokens, i);
		SHL_TEST_EXPECT(test, got == wanted, "token %zu length: expected %zu, got %zu", i, wanted, got);

		const char* actual = tokens.items[i];
		SHL_TEST_EXPECT(test, actual != NULL, "token %zu pointer is NULL", i);
		if(actual) {
			SHL_TEST_EXPECT(test, strcmp(actual, expected[i]) == 0, "token %zu: expected \"%s\", got \"%s\"", i, expected[i], actual);
		}
	}

	SHL_TEST_EXPECT(test, shl_token_toklen(tokens, count) == 0, "out-of-range toklen should be 0");
	shl_token_free(tokens);
}

static void test_defaults(shl_test_case* test) {
	shl_token_opts opts = shl_token_get_defaults();

	SHL_TEST_EXPECT(test, opts.size == 0, "size: expected 0, got %zu", opts.size);
	SHL_TEST_EXPECT(test, opts.separator == ' ', "separator: expected ' ', got '%c'", opts.separator);
	SHL_TEST_EXPECT(test, opts.quotes, "quotes should be enabled");
	SHL_TEST_EXPECT(test, opts.quetesChar == '"', "quote char: expected '\"', got '%c'", opts.quetesChar);
	SHL_TEST_EXPECT(test, opts.quouteEscape, "quote escape should be enabled");
	SHL_TEST_EXPECT(test, opts.keepQuotes, "keepQuotes should be enabled");
}

static void test_plain(shl_test_case* test) {
	shl_token_opts opts = shl_token_get_defaults();
	const char* expected[] = { "alpha", "beta", "gamma" };
	check_tokens(test, "alpha beta gamma", &opts, expected, 3);
}

static void test_quotes_kept(shl_test_case* test) {
	shl_token_opts opts = shl_token_get_defaults();
	const char* expected[] = { "\"a b\"", "c" };
	check_tokens(test, "\"a b\" c", &opts, expected, 2);
}

static void test_quotes_stripped(shl_test_case* test) {
	shl_token_opts opts = shl_token_get_defaults();
	opts.keepQuotes = false;
	const char* expected[] = { "a b", "c" };
	check_tokens(test, "\"a b\" c", &opts, expected, 2);
}

static void test_escaped_quotes(shl_test_case* test) {
	shl_token_opts opts = shl_token_get_defaults();
	opts.keepQuotes = false;
	const char* expected[] = { "say \"hi\"", "done" };
	check_tokens(test, "\"say \\\"hi\\\"\" done", &opts, expected, 2);
}

static void test_separator(shl_test_case* test) {
	shl_token_opts opts = shl_token_get_defaults();
	opts.separator = ':';
	const char* expected[] = { "a", "b", "c" };
	check_tokens(test, "a:b:c", &opts, expected, 3);
}

static void test_explicit_size(shl_test_case* test) {
	shl_token_opts opts = shl_token_get_defaults();
	opts.size = 5;
	const char* expected[] = { "left" };
	check_tokens(test, "left right", &opts, expected, 1);
}

static void test_empty(shl_test_case* test) {
	shl_token_opts opts = shl_token_get_defaults();
	shl_tokens tokens = shl_token_tokenise("", &opts);
	SHL_TEST_EXPECT(test, tokens.count != NULL, "count metadata is NULL");
	if(tokens.count) {
		SHL_TEST_EXPECT(test, *tokens.count == 0, "count: expected 0, got %zu", *tokens.count);
	}

	shl_token_free(tokens);
}

static void test_invalid(shl_test_case* test) {
	shl_token_opts opts = shl_token_get_defaults();
	shl_tokens tokens = shl_token_tokenise(NULL, &opts);

	SHL_TEST_EXPECT(test, tokens.count == NULL, "count should be NULL");
	SHL_TEST_EXPECT(test, tokens.items == NULL, "items should be NULL");

	shl_token_free(tokens);
}

static void test_file(shl_test_case* test) {
	shl_token_opts opts = shl_token_get_defaults();
	FILE* file = tmpfile();
	SHL_TEST_EXPECT(test, file != NULL, "tmpfile() failed");
	if(!file) { return; }

	fputs("one two", file);
	rewind(file);

	shl_tokens tokens = shl_token_ftokenise(file, &opts);
	SHL_TEST_EXPECT(test, tokens.count != NULL, "count metadata is NULL");
	if(tokens.count) {
		SHL_TEST_EXPECT(test, *tokens.count == 2, "count: expected 2, got %zu", *tokens.count);
		if(*tokens.count == 2) {
			SHL_TEST_EXPECT(test, strcmp(tokens.items[0], "one") == 0, "first token: expected \"one\", got \"%s\"", tokens.items[0]);
			SHL_TEST_EXPECT(test, strcmp(tokens.items[1], "two") == 0, "second token: expected \"two\", got \"%s\"", tokens.items[1]);
		}
	}

	shl_token_free(tokens);
	fclose(file);
}

int main(void) {
	shl_test_init();

	shl_test_run("defaults", test_defaults);
	shl_test_run("plain tokens", test_plain);
	shl_test_run("quoted kept", test_quotes_kept);
	shl_test_run("quoted stripped", test_quotes_stripped);
	shl_test_run("escaped quotes", test_escaped_quotes);
	shl_test_run("custom separator", test_separator);
	shl_test_run("explicit size", test_explicit_size);
	shl_test_run("empty input", test_empty);
	shl_test_run("invalid input", test_invalid);
	shl_test_run("ftokenise", test_file);

	return shl_test_summary("shl_token");
}
