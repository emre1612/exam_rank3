#include <stdio.h>
#include <stdlib.h>

int main(int ac, char **av)
{
    int n;
    int len;
    int *arr;
    int sum;
    int first;

    if (ac < 3)
        return (0);
    n = atoi(av[1]);
    len = ac - 2;
    arr = malloc(sizeof(int) * len);
    if (!arr)
        return (1);
    for (int j = 0; j < len; j++)
        arr[j] = atoi(av[j + 2]);
    for (int i = 0; i < (1 << len); i++)
    {
        sum = 0;
        for (int j = 0; j < len; j++)
        {
            if ((i >> j) & 1)
                sum += arr[j];
        }
        if (sum == n)
        {
            first = 1;
            for (int j = 0; j < len; j++)
            {
                if ((i >> j) & 1)
                {
                    if (!first)
                        printf(" ");
                    printf("%d", arr[j]);
                    first = 0;
                }
            }
            printf("\n");
        }
    }
    free(arr);
    return (0);
}