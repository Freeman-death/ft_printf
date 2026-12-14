/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   test_helpers.h                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: freeman <freeman@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/14 00:44:00 by freeman          #+#    #+#             */
/*   Updated: 2026/12/14 00:44:00 by freeman          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef TEST_HELPERS_H
# define TEST_HELPERS_H

# include <stddef.h>
# include <unistd.h>

extern char	g_outbuf[8192];
extern int	g_total;
extern int	g_failures;

int		capture_begin(int pipefd[2]);
ssize_t	capture_end(int saved, int pipefd[2]);
void	report(const char *expected, size_t ret);
void	test_basic(void);
void	test_char_null(void);
void	test_string_dec(void);
void	test_dec(void);
void	test_int_unsigned(void);
void	test_hex_lower(void);
void	test_hex_upper_percent(void);
void	test_percent_ptr(void);
void	test_ptr_values(void);

#endif
