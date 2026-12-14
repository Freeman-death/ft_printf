/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   test_helpers.c                                     :+:      :+:    :+:   */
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
#include <string.h>

char	g_outbuf[8192];
int		g_total;
int		g_failures;

int	capture_begin(int pipefd[2])
{
	int	saved;

	fflush(stdout);
	saved = dup(STDOUT_FILENO);
	if (pipe(pipefd) == -1)
		return (-1);
	dup2(pipefd[1], STDOUT_FILENO);
	close(pipefd[1]);
	return (saved);
}

ssize_t	capture_end(int saved, int pipefd[2])
{
	ssize_t	nread;
	ssize_t	total_read;
	size_t	space;

	total_read = 0;
	fflush(stdout);
	dup2(saved, STDOUT_FILENO);
	close(saved);
	nread = read(pipefd[0], g_outbuf, sizeof(g_outbuf) - 1);
	while (nread > 0)
	{
		total_read += nread;
		space = sizeof(g_outbuf) - 1 - (size_t)total_read;
		nread = read(pipefd[0], g_outbuf + total_read, space);
	}
	close(pipefd[0]);
	g_outbuf[total_read] = '\0';
	return (total_read);
}

void	report(const char *expected, size_t ret)
{
	g_total++;
	if (ret != strlen(expected) || strcmp(g_outbuf, expected) != 0)
	{
		g_failures++;
		printf("FAIL: expected [%s] (len %zu), got [%s] (ret %zu)\n",
			expected, strlen(expected), g_outbuf, ret);
	}
	else
		printf("PASS: [%s]\n", expected);
}
