#ifndef FT_PRINTF
# define FT_PRINTF


#include <stdarg.h>
#include <stddef.h>
#include <stdlib.h>
#include <unistd.h>

size_t	ft_printf(const char *format, ...);
size_t	put_arg(char token, va_list *args);
size_t	ft_putcharfd(unsigned int c, int fd);
size_t	ft_putnbrfd(long nb, int fd);
size_t	ft_putstrfd(char *, int fd);
size_t	put_dec(double nb);
size_t	put_lowhex(long nb);
size_t	put_uphex(long nb);
size_t	put_addrs(void *);
size_t	put_unsgn_dec(double);


#endif