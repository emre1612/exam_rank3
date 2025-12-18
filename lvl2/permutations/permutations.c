#include <stdio.h>
#include <stdlib.h>

int ft_strlen(char *s)
{
    int i = 0;
    while (s[i]) 
		i++;
    return i;
}

void ft_sort(char *s)
{
    int i = 0, j;
    char tmp;
    while (s[i])
    {
        j = i + 1;
        while (s[j])
        {
            if (s[i] > s[j])
            {
                tmp = s[i];
                s[i] = s[j];
                s[j] = tmp;
            }
            j++;
        }
        i++;
    }
}

void solve(char *s, char *res, int *vis, int depth, int len)
{
    int i = 0;

    if (depth == len)
    {
        puts(res);
        return;
    }
    while (i < len)
    {
        if (vis[i] == 0)
        {
            vis[i] = 1;
            res[depth] = s[i];
            solve(s, res, vis, depth + 1, len);
            vis[i] = 0;
        }
        i++;
    }
}

int main(int ac, char **av)
{
    int len;
    int *vis;
    char *res;

    if (ac != 2)
        return (0);
    len = ft_strlen(av[1]);
    ft_sort(av[1]);
    vis = calloc(len, sizeof(int));
    res = calloc(len + 1, sizeof(char));
    if (!vis || !res)
        return (1);
    solve(av[1], res, vis, 0, len);
    free(vis);
    free(res);
    return (0);
}