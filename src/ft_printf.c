/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_printf.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: freeman <freeman@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/14 00:44:00 by freeman          #+#    #+#             */
/*   Updated: 2026/12/14 00:44:00 by freeman          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../ft_printf.h"

static size_t	handle_percent(const char *format, size_t *i,
		va_list *args)
{
	size_t	out;

	out = 0;
	if (format[*i] == '%' && format[*i + 1] == '%')
	{
		out += ft_putcharfd('%', 1);
		*i += 2;
	}
	else if (format[*i] == '%' && format[*i + 1] != '\0')
	{
		out += put_arg(format[*i + 1], args);
		*i += 2;
	}
	else
	{
		out += ft_putcharfd(format[*i], 1);
		*i += 1;
	}
	return (out);
}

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
		out += handle_percent(format, &i, &args);
	va_end(args);
	return (out);
}
