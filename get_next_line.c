#include "get_next_line.h"

static char	*get_clean_stash(char *stash)
{
	char	*new_stash;
	char	*nl_pos;

	nl_pos = ft_strchr(stash, '\n');
	if (!nl_pos)
		return (free(stash), NULL);
	new_stash = ft_substr(nl_pos, 1, ft_strlen(nl_pos + 1));
	free(stash);
	if (!new_stash || *new_stash == '\0')
		return (free(new_stash), NULL);
	return (new_stash);
}

static char	*get_line_from_stash(char *stash)
{
	char	*nl_pos;
	size_t	len;

	if (!stash || !*stash)
		return (NULL);
	nl_pos = ft_strchr(stash, '\n');
	if (nl_pos)
		len = (nl_pos - stash) + 1;
	else
		len = ft_strlen(stash);
	return (ft_substr(stash, 0, len));
}

static char	*read_to_stash(int fd, char *stash)
{
	char	*buf;
	int		ret;
	size_t	len;
	size_t	cap;

	buf = malloc(BUFFER_SIZE + 1);
	if (!buf)
		return (free(stash), NULL);
	len = ft_strlen(stash);
	cap = len + 1;
	ret = 1;
	while (ret > 0)
	{
		ret = read(fd, buf, BUFFER_SIZE);
		if (ret == -1)
			return (free(buf), free(stash), NULL);
		if (ret == 0)
			break ;
		buf[ret] = '\0';
		stash = join_with_capacity(stash, buf, &len, &cap);
		if (!stash || ft_strchr(buf, '\n'))
			break ;
	}
	return (free(buf), stash);
}

char	*get_next_line(int fd)
{
	static char	*stash;
	char		*line;

	if (fd < 0 || BUFFER_SIZE <= 0)
		return (NULL);
	stash = read_to_stash(fd, stash);
	if (!stash)
		return (NULL);
	line = get_line_from_stash(stash);
	stash = get_clean_stash(stash);
	return (line);
}