#include "unit-test.h"
#include "quote.h"
#include "strbuf.h"

void test_quote__sq_quote_buf_pretty(void)
{
	static const struct test {
		const char *input;
		const char *output;
	} test[] = {
		{ "danger!", "danger\\!" },
		{ "'look out!'", "\\''look out'\\!\\'" },
		{ "", "''" },
		{ " ", "' '" },
		{ "\t", "'\t'" },
		{ "\n", "'\n'" },
		{ "$", "'$'" },
		{ "&", "'&'" },
		{ ";", "';'" },
		{ "<", "'<'" },
		{ ">", "'>'" },
		{ "[", "'['" },
		{ "]", "']'" },
		{ "(", "'('" },
		{ ")", "')'" },
		{ "{", "'{'" },
		{ "}", "'}'" },
		{ "*", "'*'" },
		{ "?", "'?'" },
		{ "#", "'#'" },
		{ "~", "'~'" },
		{ "\\", "'\\'" },
		{ "!", "\\!" },
		{ "'", "\\'" },
		{ "`", "'`'"},
		{ "\"", "'\"'" },
		{ ",", "," },
		{ "%", "%" },
		{ "+", "+" },
		{ "-", "-" },
		{ ".", "." },
		{ "/", "/" },
		{ ":", ":" },
		{ "=", "=" },
		{ "@", "@" },
		{ "_", "_" },
		{ "^", "^" },
		{ "x=a b", "x='a b'" },
		{ "~git", "'~git'" },
		{ "--foo=~git", "--foo='~git'" },
		{ "--foo=bar:~git", "--foo='bar:~git'" },
		{ "--foo=git~", "--foo=git~" },
	};
	struct strbuf buf = STRBUF_INIT;

	for (size_t i = 0; i < ARRAY_SIZE(test); i++) {
		strbuf_reset(&buf);
		sq_quote_buf_pretty(&buf, test[i].input);
		cl_assert_equal_s(test[i].output, buf.buf);
	}
	strbuf_release(&buf);
}
