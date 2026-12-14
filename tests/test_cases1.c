/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   test_cases1.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: freeman <freeman@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/14 00:44:00 by freeman          #+#    #+#             */
/*   Updated: 2026/12/14 00:44:00 by freeman          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "test_helpers.h"
#include "../ft_printf.h"
#include <limits.h>
#include <stdio.h>

void	test_basic(void)
{
	int		pipefd[2];
	int		saved;
	size_t	ret;

	saved = capture_begin(pipefd);
	ret = ft_printf("");
	capture_end(saved, pipefd);
	report("", ret);
	saved = capture_begin(pipefd);
	ret = ft_printf("hello");
	capture_end(saved, pipefd);
	report("hello", ret);
	saved = capture_begin(pipefd);
	ret = ft_printf("%c", 'A');
	capture_end(saved, pipefd);
	report("A", ret);
	saved = capture_begin(pipefd);
	ret = ft_printf("%s", "hello world");
	capture_end(saved, pipefd);
	report("hello world", ret);
}

void	test_char_null(void)
{
	int		pipefd[2];
	int		saved;
	size_t	ret;
	ssize_t	total_read;

	g_total++;
	saved = capture_begin(pipefd);
	ret = ft_printf("%c", 0);
	total_read = capture_end(saved, pipefd);
	if (ret != 1 || total_read != 1 || g_outbuf[0] != '\0')
	{
		g_failures++;
		printf("FAIL: %%c with '\\0', ret=%zu read=%zd\n", ret,
			total_read);
	}
	else
		printf("PASS: %%c with '\\0'\n");
}

void	test_string_dec(void)
{
	int		pipefd[2];
	int		saved;
	size_t	ret;

	saved = capture_begin(pipefd);
	ret = ft_printf("%s", "");
	capture_end(saved, pipefd);
	report("", ret);
	saved = capture_begin(pipefd);
	ret = ft_printf("%s", (char *) NULL);
	capture_end(saved, pipefd);
	report("(null)", ret);
	saved = capture_begin(pipefd);
	ret = ft_printf("%d", 0);
	capture_end(saved, pipefd);
	report("0", ret);
	saved = capture_begin(pipefd);
	ret = ft_printf("%d", 42);
	capture_end(saved, pipefd);
	report("42", ret);
}

void	test_dec(void)
{
	int		pipefd[2];
	int		saved;
	size_t	ret;

	saved = capture_begin(pipefd);
	ret = ft_printf("%d", -42);
	capture_end(saved, pipefd);
	report("-42", ret);
	saved = capture_begin(pipefd);
	ret = ft_printf("%d", INT_MAX);
	capture_end(saved, pipefd);
	report("2147483647", ret);
	saved = capture_begin(pipefd);
	ret = ft_printf("%d", INT_MIN);
	capture_end(saved, pipefd);
	report("-2147483648", ret);
	saved = capture_begin(pipefd);
	ret = ft_printf("%i", 42);
	capture_end(saved, pipefd);
	report("42", ret);
}

void	test_int_unsigned(void)
{
	int		pipefd[2];
	int		saved;
	size_t	ret;

	saved = capture_begin(pipefd);
	ret = ft_printf("%i", -42);
	capture_end(saved, pipefd);
	report("-42", ret);
	saved = capture_begin(pipefd);
	ret = ft_printf("%u", 0u);
	capture_end(saved, pipefd);
	report("0", ret);
	saved = capture_begin(pipefd);
	ret = ft_printf("%u", 42u);
	capture_end(saved, pipefd);
	report("42", ret);
	saved = capture_begin(pipefd);
	ret = ft_printf("%u", UINT_MAX);
	capture_end(saved, pipefd);
	report("4294967295", ret);
}
