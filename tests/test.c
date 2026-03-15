#include "../src/tinyprintf.h"

#include <criterion/criterion.h>
#include <criterion/new/assert.h>
#include <criterion/redirect.h>
#include <limits.h>

TestSuite(T1);

Test(T1, test_01, .init = cr_redirect_stdout)
{
	tinyprintf("%s [%d] %s", "Hello", -42, "world!\n");
	fflush(stdout);
	cr_expect_stdout_eq_str("Hello [-42] world!\n");
}

Test(T1, test_02, .init = cr_redirect_stdout)
{
	tinyprintf("%d\n", INT_MAX);
	fflush(stdout);
	cr_expect_stdout_eq_str("2147483647\n");
}

Test(T1, test_03, .init = cr_redirect_stdout)
{
	tinyprintf("Good morning ACU! %t Tinyprintf is cool", 12);
	fflush(stdout);
	cr_expect_stdout_eq_str("Good morning ACU! %t Tinyprintf is cool");
}

Test(T1, test_04, .init = cr_redirect_stdout)
{
	tinyprintf("%s [%x] %s", "Hello", 42, "world!");
	fflush(stdout);
	cr_expect_stdout_eq_str("Hello [2a] world!");
}

Test(T1, test_05, .init = cr_redirect_stdout)
{
	tinyprintf("%u\n", UINT_MAX);
	fflush(stdout);
	cr_expect_stdout_eq_str("4294967295\n");
}

Test(T1, test_06, .init = cr_redirect_stdout)
{
	tinyprintf("%%s", "in your head");
	fflush(stdout);
	cr_expect_stdout_eq_str("%s");
}

Test(T1, test_07, .init = cr_redirect_stdout)
{
	tinyprintf("%c%c is %s... %d too.", '4', '2', "the answer", '*');
	fflush(stdout);
	cr_expect_stdout_eq_str("42 is the answer... 42 too.");
}

Test(T1, test_08, .init = cr_redirect_stdout)
{
	int tmp = tinyprintf("%s [%d] %s", "Hello", 42, "world!\n");
	cr_expect(eq(int, tmp, 18));
}

Test(T1, test_09, .init = cr_redirect_stdout)
{
	tinyprintf("%d", 0);
	fflush(stdout);
	cr_expect_stdout_eq_str("0");
}

Test(T1, test_10, .init = cr_redirect_stdout)
{
	tinyprintf("%u", 0);
	fflush(stdout);
	cr_expect_stdout_eq_str("0");
}

Test(T1, test_11, .init = cr_redirect_stdout)
{
	tinyprintf("%o", 10);
	fflush(stdout);
	cr_expect_stdout_eq_str("12");
}
