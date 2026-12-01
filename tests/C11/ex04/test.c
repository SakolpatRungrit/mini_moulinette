// mm:files   ft_is_sort.c
// mm:allowed
// mm:proto   int ft_is_sort(int *tab, int length, int (*f)(int, int));
#include "mm.h"
#include "proto.h"

static int	cmp(int a, int b)
{
	return (a - b);
}

static int	cmp_big(int a, int b)
{
	if (a < b)
		return (-1000);
	return (a > b ? 777 : 0);
}

static void	test(const char *desc, int *tab, int length, int exp)
{
	CASE("ft_is_sort(%s, %d, cmp)", desc, length)
		CHECK_INT("return value", ft_is_sort(tab, length, cmp), exp);
}

int	main(void)
{
	int	up[] = {1, 2, 3, 4, 5};
	int	down[] = {5, 4, 3, 2, 1};
	int	same[] = {7, 7, 7, 7};
	int	up_eq[] = {1, 2, 2, 3, 3};
	int	down_eq[] = {9, 9, 4, 4, 1};
	int	bad1[] = {1, 3, 2, 4};
	int	bad2[] = {1, 2, 3, 2, 1};
	int	bad3[] = {3, 1, 2};
	int	bad_end[] = {1, 2, 3, 4, 0};
	int	bad_start[] = {9, 1, 2, 3};
	int	one[] = {42};
	int	neg[] = {-50, -10, 0, 10, 50};

	test("{1, 2, 3, 4, 5}", up, 5, 1);
	/* the subject doesn't say which direction: accepting both is the safe choice */
	test("{5, 4, 3, 2, 1}  (descending: accept both directions, the subject doesn't pick one)", down, 5, 1);
	test("{7, 7, 7, 7}", same, 4, 1);
	test("{1, 2, 2, 3, 3}", up_eq, 5, 1);
	test("{9, 9, 4, 4, 1}", down_eq, 5, 1);
	test("{-50, -10, 0, 10, 50}", neg, 5, 1);
	test("{1, 3, 2, 4}", bad1, 4, 0);
	test("{1, 2, 3, 2, 1}  (up then down)", bad2, 5, 0);
	test("{3, 1, 2}", bad3, 3, 0);
	test("{1, 2, 3, 4, 0}  (wrong only at the end)", bad_end, 5, 0);
	test("{9, 1, 2, 3}  (wrong only at the start)", bad_start, 4, 0);
	test("{42}", one, 1, 1);
	test("{1, 3, 2, 4} but length 2", bad1, 2, 1);
	test("{} length 0", up, 0, 1);
	CASE("ft_is_sort({1, 2, 3, 4, 5}, 5, f) with f returning -1000 / 0 / 777")
		CHECK_INT("return value", ft_is_sort(up, 5, cmp_big), 1);
	CASE("ft_is_sort({1, 3, 2, 4}, 4, f) with f returning -1000 / 0 / 777")
		CHECK_INT("return value", ft_is_sort(bad1, 4, cmp_big), 0);
	return (mm_done());
}
