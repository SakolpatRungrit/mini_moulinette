/* shared by ex06 and ex07: build a copy of a NULL-terminated array,
   run the sort, check every pointer is still there and the order */

static const char	*show_tab(char **w)
{
	static char	buf[1024];
	int			k = 0;
	int			i;

	k += sprintf(buf + k, "{");
	for (i = 0; w[i] && k < 900; i++)
		k += sprintf(buf + k, "%s, ", mm_show(w[i]));
	sprintf(buf + k, "%sNULL}", w[i] ? "..., " : "");
	return (buf);
}

static int	tab_len(char **t)
{
	int	n = 0;

	while (t[n])
		n++;
	return (n);
}

/* checks: same strings (as pointers) still present, NULL kept, order right */
static void	check_sorted(char **got, char **orig_ptrs, char **exp, int n)
{
	int	i;
	int	j;

	CHECK(got[n] == NULL, "the NULL at the end of the array was moved or overwritten");
	for (i = 0; i < n; i++)
	{
		int	found = 0;

		for (j = 0; j < n; j++)
			found += (got[j] == orig_ptrs[i]);
		CHECK(found == 1, "a string pointer was lost or duplicated: sort by swapping the pointers");
	}
	for (i = 0; i < n; i++)
		if (!got[i] || strcmp(got[i], exp[i]) != 0)
		{
			char	*g = strdup(show_tab(got));

			mm_fail("expected %s\n got %s", show_tab(exp), g);
			free(g);
			break ;
		}
}
