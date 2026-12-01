// mm:files   ft_sort_string_tab.c
// mm:allowed
// mm:proto   void ft_sort_string_tab(char **tab);
#include "mm.h"
#include "proto.h"
#include "sort_cases.h"

static void	test(char **in, char **exp)
{
	char	*desc = strdup(show_tab(in));

	CASE("ft_sort_string_tab(%s)", desc)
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
		ft_sort_string_tab(tab);
		check_sorted(tab, ptrs, exp, n);
		for (i = 0; i < n; i++)
			free(ptrs[i]);
		free(tab);
		free(ptrs);
	}
	free(desc);
}

int	main(void)
{
	test((char *[]){"banana", "apple", "cherry", NULL}, (char *[]){"apple", "banana", "cherry", NULL});
	test((char *[]){"a", "b", "c", "d", NULL}, (char *[]){"a", "b", "c", "d", NULL});
	test((char *[]){"d", "c", "b", "a", NULL}, (char *[]){"a", "b", "c", "d", NULL});
	test((char *[]){"same", "same", "abc", "same", NULL}, (char *[]){"abc", "same", "same", "same", NULL});
	test((char *[]){"b", "B", "a", "A", "_", "1", NULL}, (char *[]){"1", "A", "B", "_", "a", "b", NULL});
	test((char *[]){"abc", "ab", "abcd", "a", "", NULL}, (char *[]){"", "a", "ab", "abc", "abcd", NULL});
	test((char *[]){"only", NULL}, (char *[]){"only", NULL});
	test((char *[]){NULL}, (char *[]){NULL});
	test((char *[]){"z", "y", "x", "w", "v", "u", "t", "s", "r", "q", "p", "o", NULL},
		(char *[]){"o", "p", "q", "r", "s", "t", "u", "v", "w", "x", "y", "z", NULL});
	test((char *[]){"\x7f", "~", " ", "0", NULL}, (char *[]){" ", "0", "~", "\x7f", NULL});
	return (mm_done());
}
