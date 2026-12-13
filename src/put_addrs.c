#include "../ft_printf.h"
#include <stdint.h>

size_t	put_addrs(void *ptr)
{
	char		buf[32];
	size_t		out;
	size_t		i;
	unsigned int	rem;
	uintptr_t	n;

	out = 0;
	i = 0;
	n = (uintptr_t)ptr;
	out += ft_putstrfd("0x", 1);
	if (n == 0)
		out += ft_putcharfd('0', 1);
	while (n > 0)
	{
		rem = (unsigned int)(n % 16);
		if (rem < 10)
			buf[i++] = (char)('0' + rem);
		else
			buf[i++] = (char)('a' + rem - 10);
		n /= 16;
	}
	while (i > 0)
	{
		i--;
		out += ft_putcharfd(buf[i], 1);
	}
	return (out);
}
