/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   test_ft_printf.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: freeman <freeman@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/14 00:44:00 by freeman          #+#    #+#             */
/*   Updated: 2026/12/14 00:44:00 by freeman          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "test_helpers.h"
#include <stdio.h>

int	main(void)
{
	test_basic();
	test_char_null();
	test_string_dec();
	test_dec();
	test_int_unsigned();
	test_hex_lower();
	test_hex_upper_percent();
	test_percent_ptr();
	test_ptr_values();
	printf("\n%d/%d tests passed\n", g_total - g_failures, g_total);
	if (g_failures != 0)
		return (1);
	return (0);
}
