/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_putnbrfd.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: freeman <freeman@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/14 00:44:00 by freeman          #+#    #+#             */
/*   Updated: 2026/12/14 00:44:00 by freeman          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../ft_printf.h"

size_t	ft_putnbrfd(long nb, int fd)
{
	size_t			out;
	unsigned long	n;

	out = 0;
	if (nb < 0)
	{
		out += ft_putcharfd('-', fd);
		n = (unsigned long)(-(nb + 1)) + 1;
	}
	else
		n = (unsigned long)nb;
	if (n >= 10)
		out += ft_putnbrfd((long)(n / 10), fd);
	out += ft_putcharfd('0' + (n % 10), fd);
	return (out);
}
