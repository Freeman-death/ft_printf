/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   test_cases2.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: freeman <freeman@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/14 00:44:00 by freeman          #+#    #+#             */
/*   Updated: 2026/12/14 00:44:00 by freeman          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "test_helpers.h"
#include "../ft_printf.h"
#include <stdio.h>

void	test_hex_lower(void)
{
	int		pipefd[2];
	int		saved;
	size_t	ret;

	saved = capture_begin(pipefd);
	ret = ft_printf("%x", 0u);
	capture_end(saved, pipefd);
	report("0", ret);
	saved = capture_begin(pipefd);
	ret = ft_printf("%x", 255u);
	capture_end(saved, pipefd);
	report("ff", ret);
	saved = capture_begin(pipefd);
	ret = ft_printf("%x", 3735928559u);
	capture_end(saved, pipefd);
	report("deadbeef", ret);
	saved = capture_begin(pipefd);
	ret = ft_printf("%x", 4294967295u);
	capture_end(saved, pipefd);
	report("ffffffff", ret);
}

void	test_hex_upper_percent(void)
{
	int		pipefd[2];
	int		saved;
	size_t	ret;

	saved = capture_begin(pipefd);
	ret = ft_printf("%X", 0u);
	capture_end(saved, pipefd);
	report("0", ret);
	saved = capture_begin(pipefd);
	ret = ft_printf("%X", 255u);
	capture_end(saved, pipefd);
	report("FF", ret);
	saved = capture_begin(pipefd);
	ret = ft_printf("%X", 3735928559u);
	capture_end(saved, pipefd);
	report("DEADBEEF", ret);
	saved = capture_begin(pipefd);
	ret = ft_printf("%%");
	capture_end(saved, pipefd);
	report("%", ret);
}

void	test_percent_ptr(void)
{
	int		pipefd[2];
	int		saved;
	size_t	ret;

	saved = capture_begin(pipefd);
	ret = ft_printf("100%%");
	capture_end(saved, pipefd);
	report("100%", ret);
	saved = capture_begin(pipefd);
	ret = ft_printf("%p", (void *) NULL);
	capture_end(saved, pipefd);
	report("0x0", ret);
	saved = capture_begin(pipefd);
	ret = ft_printf("%s=%d (%x)", "x", 42, 42u);
	capture_end(saved, pipefd);
	report("x=42 (2a)", ret);
	saved = capture_begin(pipefd);
	ret = ft_printf("%c %s %d %x %%", 'A', "hello", -1, 255u);
	capture_end(saved, pipefd);
	report("A hello -1 ff %", ret);
}

void	test_ptr_values(void)
{
	int		pipefd[2];
	int		saved;
	size_t	ret;
	int		x;
	char	exp[64];

	x = 42;
	snprintf(exp, sizeof(exp), "%p", (void *)&x);
	saved = capture_begin(pipefd);
	ret = ft_printf("%p", (void *)&x);
	capture_end(saved, pipefd);
	report(exp, ret);
	snprintf(exp, sizeof(exp), "%p", (void *)"hello");
	saved = capture_begin(pipefd);
	ret = ft_printf("%p", (void *)"hello");
	capture_end(saved, pipefd);
	report(exp, ret);
}
