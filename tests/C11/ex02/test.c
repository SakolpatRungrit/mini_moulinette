// mm:files   ft_any.c
// mm:allowed
// mm:proto   int ft_any(char **tab, int (*f)(char *));
#include "mm.h"
#include "proto.h"

static int	starts_a(char *s)
{
	return (s[0] == 'a');
}

static int	ret42_if_long(char *s)
{
	return (strlen(s) > 5 ? 42 : 0);
}

static int	is_empty(char *s)
{
	return (s[0] == '\0');
}

static void	test(const char *desc, char **tab, int (*f)(char *), const char *fname, int exp)
{
	CASE("ft_any(%s, %s)", desc, fname)
		CHECK_INT("return value", ft_any(tab, f), exp);
}

int	main(void)
{
	char	*t1[] = {"hello", "apple", "world", NULL};
	char	*t2[] = {"hello", "world", NULL};
	char	*t3[] = {NULL};
	char	*t4[] = {"abc", NULL};
	char	*t5[] = {"no", "", "yes", NULL};
	char	*t6[] = {"x", "y", "z", "last_long_one", NULL};

	test("{\"hello\", \"apple\", \"world\", NULL}", t1, starts_a, "starts_with_a", 1);
	test("{\"hello\", \"world\", NULL}", t2, starts_a, "starts_with_a", 0);
	test("{NULL}  (empty array)", t3, starts_a, "starts_with_a", 0);
	test("{\"abc\", NULL}", t4, starts_a, "starts_with_a", 1);
	test("{\"no\", \"\", \"yes\", NULL}", t5, is_empty, "is_empty", 1);
	test("{\"x\", \"y\", \"z\", \"last_long_one\", NULL}  (match is the last one)", t6, ret42_if_long, "returns 42 if long", 1);
	test("{\"hello\", \"world\", NULL}", t2, is_empty, "is_empty", 0);
	CASE("ft_any returns exactly 1, even when f returns 42")
		CHECK_INT("return value", ft_any(t6, ret42_if_long), 1);
	return (mm_done());
}
