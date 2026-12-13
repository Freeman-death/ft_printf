#include "../ft_printf.h"

size_t	ft_putcharfd(unsigned int c, int fd)
{
	char	ch;

	ch = (char)c;
	if (write(fd, &ch, 1) == -1)
		return (0);
	return (1);
}
