#include <stdio.h>
#include <stdlib.h>

int is_safe(int *tab, int c, int r)
{
    int i = 0;
    int dist;
    int diff;

    while (i < c)
    {
        if (tab[i] == r)
            return (0);
        dist = c - i;
        diff = tab[i] - r;
        if (diff < 0)
            diff = -diff;
        if (diff == dist)
            return (0);
        i++;
    }
    return (1);
}

void solve(int n, int c, int *tab)
{
    int i = 0;

    if (c == n)
    {
        while (i < n)
        {
            printf("%d", tab[i]);
            if (i < n - 1)
                printf(" ");
            i++;
        }
        printf("\n");
        return;
    }
    i = 0;
    while (i < n)
    {
        if (is_safe(tab, c, i))
        {
            tab[c] = i;
            solve(n, c + 1, tab);
        }
        i++;
    }
}

int main(int ac, char **av)
{
    int n;
    int *tab;

    if (ac != 2)
        return (0);
    n = atoi(av[1]);
    tab = malloc(sizeof(int) * n);
    if (!tab)
        return (0);
    solve(n, 0, tab);
    free(tab);
    return (0);
}