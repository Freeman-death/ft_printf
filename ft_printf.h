/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_printf.h                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: freeman <freeman@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/14 00:44:00 by freeman          #+#    #+#             */
/*   Updated: 2026/12/14 00:44:00 by freeman          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef FT_PRINTF_H
# define FT_PRINTF_H

# include <stdarg.h>
# include <stddef.h>
# include <stdlib.h>
# include <unistd.h>

size_t	ft_printf(const char *format, ...);
size_t	put_arg(char token, va_list *args);
size_t	ft_putcharfd(unsigned int c, int fd);
size_t	ft_putnbrfd(long nb, int fd);
size_t	ft_putstrfd(char *s, int fd);
size_t	put_dec(double nb);
size_t	put_lowhex(unsigned int nb);
size_t	put_uphex(long nb);
size_t	put_addrs(void *ptr);
size_t	put_unsgn_dec(double nb);

#endif
