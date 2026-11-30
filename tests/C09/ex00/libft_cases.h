/* Tests for the 5 functions inside libft.a (C09 ex00 and ex01).
   test.c is linked against the libft.a that your script / Makefile built,
   so these only pass if the library really contains working functions. */

static int	ref_diff(const char *a, const char *b)
{
	while (*a && *a == *b)
	{
		a++;
		b++;
	}
	return ((unsigned char)*a - (unsigned char)*b);
}

int	main(void)
{
	const char	chars[] = "aZ0 ~\n";
	const int	v[][2] = {{1, 2}, {42, -42}, {0, 0}, {INT_MIN, INT_MAX}};
	char		*s[] = {"Hello", "", "Hello World!", "with\nnewline\n", "42"};
	char		*t[][2] = {{"abc", "abc"}, {"", ""}, {"", "a"}, {"a", ""}, {"abc", "abd"},
		{"abd", "abc"}, {"abc", "abcd"}, {"ABC", "abc"}, {"same\0diff", "same\0else"}};
	int			i;

	for (i = 0; chars[i]; i++)
		CASE("libft.a: ft_putchar(%s)", mm_showm(&chars[i], 1))
		{
			ft_putchar(chars[i]);
			CHECK_OUTPUT_N(&chars[i], 1);
		}
	for (i = 0; i < (int)(sizeof(v) / sizeof(*v)); i++)
		CASE("libft.a: a = %d, b = %d; ft_swap(&a, &b)", v[i][0], v[i][1])
		{
			int	a = v[i][0];
			int	b = v[i][1];

			ft_swap(&a, &b);
			CHECK_INT("a", a, v[i][1]);
			CHECK_INT("b", b, v[i][0]);
		}
	for (i = 0; i < (int)(sizeof(s) / sizeof(*s)); i++)
		CASE("libft.a: ft_putstr(%s)", mm_show(s[i]))
		{
			char	*copy = strdup(s[i]);

			ft_putstr(copy);
			CHECK_OUTPUT(s[i]);
			free(copy);
		}
	for (i = 0; i < (int)(sizeof(s) / sizeof(*s)); i++)
		CASE("libft.a: ft_strlen(%s)", mm_show(s[i]))
		{
			char	*copy = strdup(s[i]);

			CHECK_INT("return value", ft_strlen(copy), (int)strlen(s[i]));
			free(copy);
		}
	for (i = 0; i < (int)(sizeof(t) / sizeof(*t)); i++)
		CASE("libft.a: ft_strcmp(%s, %s)", mm_show(t[i][0]), mm_show(t[i][1]))
		{
			char	*a = strdup(t[i][0]);
			char	*b = strdup(t[i][1]);

			CHECK_SIGN("return value", ft_strcmp(a, b), strcmp(t[i][0], t[i][1]));
			free(a);
			free(b);
		}
	SOFT("libft.a: ft_strcmp(\"abc\", \"abd\") returns the exact difference %d",
		ref_diff("abc", "abd"))
		CHECK_INT("return value", ft_strcmp("abc", "abd"), ref_diff("abc", "abd"));
	return (mm_done());
}
