/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   put_lowhex.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: freeman <freeman@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/14 00:44:00 by freeman          #+#    #+#             */
/*   Updated: 2026/12/14 00:44:00 by freeman          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../ft_printf.h"

size_t	put_lowhex(long nb)
{
	size_t			out;
	unsigned int	n;
	unsigned int	rem;

	out = 0;
	n = (unsigned int)nb;
	if (n >= 16)
		out += put_lowhex(n / 16);
	rem = n % 16;
	if (rem < 10)
		out += ft_putcharfd('0' + rem, 1);
	else
		out += ft_putcharfd('a' + rem - 10, 1);
	return (out);
}
