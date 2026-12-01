// mm:files   ft_foreach.c
// mm:allowed
// mm:proto   void ft_foreach(int *tab, int length, void (*f)(int));
#include "mm.h"
#include "proto.h"

static int	g_seen[64];
static int	g_calls;

static void	record(int n)
{
	if (g_calls < 64)
		g_seen[g_calls] = n;
	g_calls++;
}

static void	test(const char *desc, int *tab, int length)
{
	CASE("ft_foreach(%s, %d, f)", desc, length)
	{
		int	i;

		g_calls = 0;
		ft_foreach(tab, length, record);
		CHECK_INT("number of calls to f", g_calls, length);
		for (i = 0; i < length && i < g_calls; i++)
			CHECK(g_seen[i] == tab[i], "call #%d: f got %d, expected %d (f must be called on each element, in order)",
				i + 1, g_seen[i], tab[i]);
	}
}

int	main(void)
{
	int	a[] = {1, 2, 3, 4, 5};
	int	b[] = {42};
	int	c[] = {-5, 0, INT_MAX, INT_MIN, 7, 7};
	int	d[40];
	int	i;

	for (i = 0; i < 40; i++)
		d[i] = i * 3 - 20;
	test("{1, 2, 3, 4, 5}", a, 5);
	test("{42}", b, 1);
	test("{-5, 0, INT_MAX, INT_MIN, 7, 7}", c, 6);
	test("{1, 2, 3, 4, 5} but length 3", a, 3);
	test("40 numbers", d, 40);
	test("{1, 2, 3, 4, 5} with length 0 (f never called)", a, 0);
	return (mm_done());
}
