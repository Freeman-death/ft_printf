/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   put_arg.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: freeman <freeman@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/14 00:44:00 by freeman          #+#    #+#             */
/*   Updated: 2026/12/14 00:44:00 by freeman          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../ft_printf.h"

size_t	put_arg(char token, va_list *args)
{
	size_t	out;

	out = 0;
	if (token == 'i')
		out += ft_putnbrfd((long)va_arg(*args, int), 1);
	else if (token == 'd')
		out += put_dec((double)va_arg(*args, int));
	else if (token == 'c')
		out += ft_putcharfd((unsigned int)va_arg(*args, int), 1);
	else if (token == 's')
		out += ft_putstrfd(va_arg(*args, char *), 1);
	else if (token == 'x')
		out += put_lowhex((long)va_arg(*args, unsigned int));
	else if (token == 'X')
		out += put_uphex((long)va_arg(*args, unsigned int));
	else if (token == 'p')
		out += put_addrs(va_arg(*args, void *));
	else if (token == 'u')
		out += put_unsgn_dec((double)va_arg(*args, unsigned int));
	else
	{
		out += ft_putcharfd('%', 1);
		out += ft_putcharfd(token, 1);
	}
	return (out);
}
