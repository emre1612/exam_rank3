#include <unistd.h>
#include <stdlib.h>
#include <string.h>
#include <stdio.h>

int main(int ac, char **av)
{
    if (ac != 2 || !av[1][0])
        return (1);

    char *needle = av[1];
    int len = strlen(needle);
    
    char *buf = malloc(len + 1);
    if (!buf)
    {
        fprintf(stderr, "Error: malloc\n");
        return (1);
    }

    char read_buf[128];
    int buf_len = 0;
    int ret;

    while ((ret = read(0, read_buf, 128)) > 0)
    {
        for (int i = 0; i < ret; i++)
        {
            buf[buf_len] = read_buf[i];
            buf_len++;

            if (buf_len == len)
            {
                if (memcmp(buf, needle, len) == 0)
                {
                    for (int k = 0; k < len; k++)
                        write(1, "*", 1);
                    buf_len = 0;
                }
                else
                {
                    write(1, &buf[0], 1);
                    memmove(buf, buf + 1, len - 1);
                    buf_len--;
                }
            }
        }
    }

    if (ret < 0)
    {
        fprintf(stderr, "Error: read\n");
        free(buf);
        return (1);
    }

    if (buf_len > 0)
        write(1, buf, buf_len);

    free(buf);
    return (0);
}