#include "../ft_printf.h"

size_t	ft_printf(const char *format, ...)
{
	size_t	out;
	size_t	i;
	va_list	args;

	out = 0;
	i = 0;
	if (!format)
		return (0);
	va_start(args, format);
	while (format[i])
	{
		if (format[i] == '%' && format[i + 1] == '%')
		{
			out += ft_putcharfd('%', 1);
			i += 2;
		}
		else if (format[i] == '%' && format[i + 1] != '\0')
		{
			out += put_arg(format[i + 1], &args);
			i += 2;
		}
		else
		{
			out += ft_putcharfd(format[i], 1);
			i++;
		}
	}
	va_end(args);
	return (out);
}
