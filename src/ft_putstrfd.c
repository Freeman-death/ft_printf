#include "../ft_printf.h"

size_t	ft_putstrfd(char *s, int fd)
{
	size_t	out;
	size_t	i;

	out = 0;
	i = 0;
	if (!s)
		s = "(null)";
	while (s[i])
	{
		out += ft_putcharfd(s[i], fd);
		i++;
	}
	return (out);
}
