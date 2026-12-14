/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   put_unsgn_dec.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: freeman <freeman@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/14 00:44:00 by freeman          #+#    #+#             */
/*   Updated: 2026/12/14 00:44:00 by freeman          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../ft_printf.h"

size_t	put_unsgn_dec(double nb)
{
	char			buf[32];
	size_t			out;
	size_t			i;
	unsigned long	n;

	out = 0;
	i = 0;
	n = (unsigned long)nb;
	if (n == 0)
		return (ft_putcharfd('0', 1));
	while (n > 0)
	{
		buf[i++] = (char)('0' + (n % 10));
		n /= 10;
	}
	while (i > 0)
	{
		i--;
		out += ft_putcharfd(buf[i], 1);
	}
	return (out);
}
