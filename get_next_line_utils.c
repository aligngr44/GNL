#include "get_next_line.h"

size_t	ft_strlen(const char *s)
{
	size_t	i;

	i = 0;
	while (s && s[i])
		i++;
	return (i);
}

char	*ft_strchr(const char *s, int c)
{
	if (!s)
		return (NULL);
	while (*s)
	{
		if (*s == (char)c)
			return ((char *)s);
		s++;
	}
	return (NULL);
}

char	*ft_substr(char const *s, unsigned int start, size_t len)
{
	char	*str;
	size_t	i;

	if (!s)
		return (NULL);
	if (start >= ft_strlen(s))
	{
		str = malloc(1);
		if (str)
			str[0] = '\0';
		return (str);
	}
	if (len > ft_strlen(s + start))
		len = ft_strlen(s + start);
	str = malloc(len + 1);
	if (!str)
		return (NULL);
	i = 0;
	while (i < len)
		str[i++] = s[start++];
	str[i] = '\0';
	return (str);
}

char	*join_with_capacity(char *stash, char *buf, size_t *len, size_t *cap)
{
	char	*new_stash;
	size_t	i;
	size_t	b_len;

	b_len = ft_strlen(buf);
	if (*len + b_len + 1 > *cap)
	{
		*cap = (*len + b_len) * 2;
		new_stash = malloc(*cap);
		if (!new_stash)
			return (free(stash), NULL);
		i = -1;
		while (++i < *len && stash)
			new_stash[i] = stash[i];
		free(stash);
		stash = new_stash;
	}
	i = -1;
	while (buf[++i])
		stash[*len + i] = buf[i];
	*len += b_len;
	stash[*len] = '\0';
	return (stash);
}