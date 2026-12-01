// mm:files   ft_advanced_sort_string_tab.c
// mm:allowed
// mm:proto   void ft_advanced_sort_string_tab(char **tab, int (*cmp)(char *, char *));
#include "mm.h"
#include "proto.h"
#include "../ex06/sort_cases.h"

static int	g_calls;

static int	asc(char *a, char *b)
{
	g_calls++;
	while (*a && *a == *b)
	{
		a++;
		b++;
	}
	return ((unsigned char)*a - (unsigned char)*b);
}

static int	desc_(char *a, char *b)
{
	return (-asc(a, b));
}

static int	by_len(char *a, char *b)
{
	g_calls++;
	return ((int)strlen(a) - (int)strlen(b));
}

static int	big_vals(char *a, char *b)
{
	int	r = asc(a, b);

	return (r < 0 ? -1000 : r > 0 ? 999 : 0);
}

static void	test(char **in, int (*cmp)(char *, char *), const char *cname, char **exp)
{
	char	*d = strdup(show_tab(in));

	CASE("ft_advanced_sort_string_tab(%s, %s)", d, cname)
	{
		int		n = tab_len(in);
		char	**tab = malloc(sizeof(char *) * (n + 1));
		char	**ptrs = malloc(sizeof(char *) * (n + 1));
		int		i;

		for (i = 0; i <= n; i++)
		{
			tab[i] = in[i] ? strdup(in[i]) : NULL;
			ptrs[i] = tab[i];
		}
		g_calls = 0;
		ft_advanced_sort_string_tab(tab, cmp);
		if (n > 1)
			CHECK(g_calls > 0, "cmp was never called: you must compare with the cmp given as argument");
		check_sorted(tab, ptrs, exp, n);
		for (i = 0; i < n; i++)
			free(ptrs[i]);
		free(tab);
		free(ptrs);
	}
	free(d);
}

int	main(void)
{
	test((char *[]){"banana", "apple", "cherry", NULL}, asc, "strcmp-like",
		(char *[]){"apple", "banana", "cherry", NULL});
	test((char *[]){"banana", "apple", "cherry", NULL}, desc_, "reverse strcmp",
		(char *[]){"cherry", "banana", "apple", NULL});
	test((char *[]){"ccc", "a", "dddd", "bb", NULL}, by_len, "compare lengths",
		(char *[]){"a", "bb", "ccc", "dddd", NULL});
	test((char *[]){"zz", "y", "xxxx", "www", NULL}, by_len, "compare lengths  (not alphabetical!)",
		(char *[]){"y", "zz", "www", "xxxx", NULL});
	test((char *[]){"d", "c", "b", "a", NULL}, big_vals, "cmp returning -1000 / 0 / 999",
		(char *[]){"a", "b", "c", "d", NULL});
	test((char *[]){"same", "x", "same", "a", NULL}, asc, "strcmp-like",
		(char *[]){"a", "same", "same", "x", NULL});
	test((char *[]){"only", NULL}, asc, "strcmp-like", (char *[]){"only", NULL});
	test((char *[]){NULL}, asc, "strcmp-like", (char *[]){NULL});
	return (mm_done());
}
