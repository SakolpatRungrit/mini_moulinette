// mm:files   Makefile
// mm:extra   *.c *.h
// mm:name    do-op
// mm:allowed write
// mm:type    progmake
/* Your Makefile builds do-op, then these cases run it.
   Numbers are read like ft_atoi from C04: spaces, then any number of
   '+' and '-' (odd number of '-' = negative), then digits. */
#include "mm.h"

static void	op(const char *a, const char *o, const char *b, const char *exp)
{
	CASE("./do-op %s %s %s", mm_show(a), mm_show(o), mm_show(b))
	{
		RUN("./do-op", (char *)a, (char *)o, (char *)b);
		CHECK_PROG_OUTPUT(exp);
	}
}

static void	soft_op(const char *a, const char *o, const char *b, const char *exp)
{
	SOFT("./do-op %s %s %s", mm_show(a), mm_show(o), mm_show(b))
	{
		RUN("./do-op", (char *)a, (char *)o, (char *)b);
		CHECK_PROG_OUTPUT(exp);
	}
}

int	main(void)
{
	/* the examples from the subject */
	op("42", "+", "21", "63\n");
	op("1", "+", "1", "2\n");
	op("42amis", "-", "--+-20toto12", "62\n");
	op("1", "p", "1", "0\n");
	op("1", "+", "toto3", "1\n");
	op("toto3", "+", "4", "4\n");
	op("foo", "plus", "bar", "0\n");
	op("25", "/", "0", "Stop : division by zero\n");
	op("25", "%", "0", "Stop : modulo by zero\n");
	/* every operator */
	op("7", "+", "5", "12\n");
	op("7", "-", "5", "2\n");
	op("7", "*", "5", "35\n");
	op("7", "/", "5", "1\n");
	op("7", "%", "5", "2\n");
	op("-7", "/", "2", "-3\n");
	op("-7", "%", "2", "-1\n");
	op("3", "-", "10", "-7\n");
	op("0", "*", "123456", "0\n");
	op("0", "/", "5", "0\n");
	op("2147483647", "+", "0", "2147483647\n");
	op("-2147483648", "+", "0", "-2147483648\n");
	op("-2147483647", "-", "1", "-2147483648\n");
	op("46340", "*", "46340", "2147395600\n");
	/* atoi rules */
	op("   \t\n\v\f\r42", "+", "0", "42\n");
	op("+-+-+-5", "*", "1", "-5\n");
	op("--5", "*", "1", "5\n");
	op("", "+", "3", "3\n");
	op("5", "*", "", "0\n");
	op("- 5", "+", "1", "1\n");
	op("0", "/", "abc", "Stop : division by zero\n");
	op("9", "%", "-0", "Stop : modulo by zero\n");
	/* bad operators */
	op("1", "x", "1", "0\n");
	op("1", "", "1", "0\n");
	op("6", "^", "2", "0\n");
	soft_op("1", "++", "1", "0\n");
	soft_op("1", "+ ", "1", "0\n");
	/* wrong number of arguments: print nothing */
	CASE("./do-op  (no arguments: prints nothing)")
	{
		RUN("./do-op");
		CHECK_PROG_OUTPUT("");
	}
	CASE("./do-op 1 +  (2 arguments: prints nothing)")
	{
		RUN("./do-op", "1", "+");
		CHECK_PROG_OUTPUT("");
	}
	CASE("./do-op 1 + 1 1  (4 arguments: prints nothing)")
	{
		RUN("./do-op", "1", "+", "1", "1");
		CHECK_PROG_OUTPUT("");
	}
	return (mm_done());
}
