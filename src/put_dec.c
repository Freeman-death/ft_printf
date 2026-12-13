#include "../ft_printf.h"

size_t	put_dec(double nb)
{
	return (ft_putnbrfd((long)nb, 1));
}
