// mm:files   ft_count_if.c
// mm:allowed
// mm:proto   int ft_count_if(char **tab, int length, int (*f)(char *));
#include "mm.h"
#include "proto.h"

static int	g_calls;

static int	starts_a(char *s)
{
	g_calls++;
	return (s[0] == 'a');
}

static int	ret42_if_long(char *s)
{
	g_calls++;
	return (strlen(s) > 3 ? 42 : 0);
}

static void	test(const char *desc, char **tab, int length, int (*f)(char *), const char *fname, int exp)
{
	CASE("ft_count_if(%s, %d, %s)", desc, length, fname)
	{
		g_calls = 0;
		CHECK_INT("return value", ft_count_if(tab, length, f), exp);
		CHECK(g_calls <= length, "f was called %d times but length is %d (read past the end?)", g_calls, length);
	}
}

int	main(void)
{
	char	*t1[] = {"apple", "banana", "avocado", "cherry", "apricot"};
	char	*t2[] = {"bb", "cc", "dd"};
	char	*t3[] = {"a", "aa", "aaa", "aaaa", "aaaaa", "aaaaaa"};
	char	*t4[] = {"", "a", ""};

	test("{apple, banana, avocado, cherry, apricot}", t1, 5, starts_a, "starts_with_a", 3);
	test("{bb, cc, dd}", t2, 3, starts_a, "starts_with_a", 0);
	test("{a, aa, aaa, aaaa, aaaaa, aaaaaa}", t3, 6, starts_a, "starts_with_a", 6);
	test("{apple, banana, avocado, cherry, apricot} but length 2", t1, 2, starts_a, "starts_with_a", 1);
	test("{a, aa, ...} with length 0", t3, 0, starts_a, "starts_with_a", 0);
	test("{a, aa, aaa, aaaa, aaaaa, aaaaaa}  (f returns 42, not 1)", t3, 6, ret42_if_long, "returns 42 if long", 3);
	test("{\"\", \"a\", \"\"}", t4, 3, starts_a, "starts_with_a", 1);
	return (mm_done());
}
