#include "get_next_line.h"
#include <stdio.h>
#include <fcntl.h>

int	main(void)
{
	int		fd;
	char	*line;

	// Test etmek istediğin dosya adını buraya yaz
	fd = open("test.txt", O_RDONLY);
	if (fd < 0)
		return (1);
	
	// GNL NULL dönene kadar (dosya bitene kadar) oku ve bas
	while ((line = get_next_line(fd)))
	{
		printf("%s", line);
	}
	
	close(fd);
	return (0);
}