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

size_t	put_lowhex(unsigned int nb)
{
	size_t out;

	out = 0;
	if (nb >= 16)
		out += put_lowhex(nb / 16);
	if (nb % 16 < 10)
		out +=ft_putcharfd('0' + nb % 16, 1);
	else
		out += ft_putcharfd('a' + (nb % 16) - 10, 1);
	return (out);
}