#include "get_next_line.h"

char	*ft_join(char *s1, char *s2)
{
	char	*res;
	int		len1 = 0;
	int		len2 = 0;
	int		i = 0;
	int		j = 0;

	while (s1 && s1[len1])
		len1++;
	while (s2 && s2[len2])
		len2++;
	res = malloc(len1 + len2 + 1);
	if (!res)
		return (free(s1), NULL);
	while (s1 && s1[i])
	{
		res[i] = s1[i];
		i++;
	}
	while (s2 && s2[j])
	{
		res[i + j] = s2[j];
		j++;
	}
	res[i + j] = '\0';
	free(s1);
	return (res);
}

char	*get_next_line(int fd)
{
	static char	*stash;
	char		buf[BUFFER_SIZE + 1];
	char		*line;
	char		*temp;
	int			r = 1;
	int			i = 0;
	int			k = 0;

	if (fd < 0 || BUFFER_SIZE <= 0)
		return (NULL);
	while (r > 0)
	{
		i = 0;
		while (stash && stash[i] && stash[i] != '\n')
			i++;
		if (stash && stash[i] == '\n')
			break ;
		r = read(fd, buf, BUFFER_SIZE);
		if (r == -1)
			return (free(stash), stash = NULL, NULL);
		buf[r] = '\0';
		if (r == 0 && (!stash || !*stash))
			break ;
		stash = ft_join(stash, buf);
	}
	if (!stash || !*stash)
		return (free(stash), stash = NULL, NULL);
	line = malloc(i + (stash[i] == '\n') + 1);
	if (!line)
		return (free(stash), stash = NULL, NULL);
	while (k < i)
	{
		line[k] = stash[k];
		k++;
	}
	if (stash[i] == '\n')
		line[k++] = '\n';
	line[k] = '\0';
	temp = ft_join(NULL, stash + k);
	free(stash);
	stash = temp;
	return (line);
}