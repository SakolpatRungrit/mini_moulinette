// mm:files   ft_map.c
// mm:allowed malloc
// mm:proto   int *ft_map(int *tab, int length, int (*f)(int));
#include "mm.h"
#include "proto.h"

static int	g_calls;

static int	dbl(int n)
{
	g_calls++;
	return (n * 2);
}

static int	neg(int n)
{
	g_calls++;
	return (-n);
}

static int	is_even(int n)
{
	g_calls++;
	return (n % 2 == 0);
}

static void	test(const char *desc, int *tab, int length, int (*f)(int), int (*ref)(int), const char *fname)
{
	CASE("ft_map(%s, %d, %s)", desc, length, fname)
	{
		int	*copy = malloc(sizeof(int) * (length ? length : 1));
		int	*res;
		int	i;

		memcpy(copy, tab, sizeof(int) * length);
		g_calls = 0;
		res = ft_map(copy, length, f);
		CHECK(res != NULL, "returned NULL");
		if (res)
		{
			CHECK(res != copy, "returned the same array: ft_map must return a NEW array (malloc)");
			g_calls = 0;
			for (i = 0; i < length; i++)
			{
				int	exp = ref(tab[i]);

				CHECK(res[i] == exp, "result[%d]: expected %d, got %d", i, exp, res[i]);
			}
			for (i = 0; i < length; i++)
				CHECK(copy[i] == tab[i], "the original array was changed at [%d]: %d became %d", i, tab[i], copy[i]);
			if (res != copy)
				free(res);
		}
		free(copy);
	}
}

int	main(void)
{
	int	a[] = {1, 2, 3, 4, 5};
	int	b[] = {-7, 0, 100000, -1};
	int	c[64];
	int	i;

	for (i = 0; i < 64; i++)
		c[i] = i - 32;
	test("{1, 2, 3, 4, 5}", a, 5, dbl, dbl, "x2");
	test("{-7, 0, 100000, -1}", b, 4, neg, neg, "negate");
	test("{1, 2, 3, 4, 5}", a, 5, is_even, is_even, "is_even");
	test("{1, 2, 3, 4, 5} but length 2", a, 2, dbl, dbl, "x2");
	test("64 numbers", c, 64, neg, neg, "negate");
	SOFT("ft_map(tab, 0, f)  (length 0: no crash, f never called)")
	{
		int	*res;

		g_calls = 0;
		res = ft_map(a, 0, dbl);
		CHECK_INT("calls to f", g_calls, 0);
		if (res != a)
			free(res);
	}
	return (mm_done());
}
