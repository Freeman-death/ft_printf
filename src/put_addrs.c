/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   put_addrs.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: freeman <freeman@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/14 00:44:00 by freeman          #+#    #+#             */
/*   Updated: 2026/12/14 00:44:00 by freeman          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../ft_printf.h"
#include <stdint.h>

static size_t	put_rev_buf(char *buf, size_t i)
{
	size_t	out;

	out = 0;
	while (i > 0)
	{
		i--;
		out += ft_putcharfd(buf[i], 1);
	}
	return (out);
}

static size_t	put_hex_buf(uintptr_t n, char *buf)
{
	size_t			i;
	unsigned int	rem;

	i = 0;
	while (n > 0)
	{
		rem = (unsigned int)(n % 16);
		if (rem < 10)
			buf[i++] = (char)('0' + rem);
		else
			buf[i++] = (char)('a' + rem - 10);
		n /= 16;
	}
	return (i);
}

size_t	put_addrs(void *ptr)
{
	char		buf[32];
	size_t		out;
	size_t		i;
	uintptr_t	n;

	out = 0;
	i = 0;
	n = (uintptr_t)ptr;
	out += ft_putstrfd("0x", 1);
	if (n == 0)
		out += ft_putcharfd('0', 1);
	i = put_hex_buf(n, buf);
	out += put_rev_buf(buf, i);
	return (out);
}
