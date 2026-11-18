/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_printf.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ncanchel <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/15 12:23:04 by ncanchel          #+#    #+#             */
/*   Updated: 2026/11/19 00:05:34 by ncanchel         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <stdio.h>
#include "include/ft_printf.h"

int	format_decider(va_list args, const char c, t_cfg *cfg)
{
	if (c == 'c')
		return (m_putchar(va_arg(args, int), cfg));
	if (c == 's')
		return (m_putstr(va_arg(args, char *), cfg));
	if (c == '%')
		return (m_putchar('%', cfg));
	if (c == 'd' || c == 'i')
		return (m_putnbr(va_arg(args, int), cfg));
	if (c == 'u')
		return (m_putunnbr(va_arg(args, unsigned int), cfg));
	if (c == 'x' || c == 'X')
		return (m_puthexa(c, va_arg(args, unsigned int), cfg));
	if (c == 'p')
		return (m_putadr(va_arg(args, void *), cfg));
	return (0);
}

int	ft_printf(const char *str, ...)
{
	va_list	args;
	t_cfg	cfg;

	if (!str)
		return (0);
	config_init(&cfg);
	va_start(args, str);
	while (str[cfg.idx] != '\0')
	{
		if (str[cfg.idx] == '%' && format_is_coming(str, &cfg))
		{
			cfg.idx++;
			flags_getter(str, &cfg);
			update_flags_priority(&cfg);
			cfg.len += format_decider(args, str[cfg.idx], &cfg);
			config_reset(&cfg);
		}
		else
			cfg.len += b_putchar(str[cfg.idx]);
		cfg.idx++;
	}
	va_end(args);
	return (cfg.len);
}
/*
#include <stdio.h>
int	main(void)
{
	printf("ORG = %5c", 'X');
	ft_printf("MOI = %5c", 'X');
}
*/


#include <stdio.h>
#include <string.h>
#include <unistd.h>
#include <limits.h>
#include "include/ft_printf.h"

#pragma GCC diagnostic ignored "-Wformat"

int	main(void)
{
	char	b1[4096];
	char	b2[4096];
	int		fd;
	int		saved;
	int		r1;
	int		r2;
	int		n1;
	int		n2;
	int		ok = 0;
	int		ko = 0;

	alarm(10);
	fd = fileno(tmpfile());
	saved = dup(1);

#define T(...) do { \
	fflush(stdout); \
	dup2(fd, 1); \
	r1 = ft_printf(__VA_ARGS__); \
	fflush(stdout); \
	lseek(fd, 0, SEEK_SET); \
	n1 = read(fd, b1, sizeof(b1) - 1); \
	ftruncate(fd, 0); \
	lseek(fd, 0, SEEK_SET); \
	r2 = printf(__VA_ARGS__); \
	fflush(stdout); \
	lseek(fd, 0, SEEK_SET); \
	n2 = read(fd, b2, sizeof(b2) - 1); \
	ftruncate(fd, 0); \
	lseek(fd, 0, SEEK_SET); \
	dup2(saved, 1); \
	if (r1 == r2 && n1 == n2 && !memcmp(b1, b2, n1)) \
		ok++; \
	else { \
		ko++; \
		printf("[KO] %s\n  attendu : |%.*s| ret=%d\n  obtenu  : |%.*s| ret=%d\n", \
			#__VA_ARGS__, n2, b2, r2, n1, b1, r1); \
	} \
} while (0)

	T("%c", 'a');
	T("%5c", 'a');
	T("%-5c", 'a');
	T("%1c", 'a');
	T("%c", 0);
	T("%s", "hello");
	T("%s", "");
	T("%s", (char *)0);
	T("%10s", "hello");
	T("%-10s", "hello");
	T("%3s", "hello");
	T("%.3s", "hello");
	T("%.0s", "hello");
	T("%.s", "hello");
	T("%.10s", "hello");
	T("%10.3s", "hello");
	T("%-10.3s", "hello");
	T("%10s", (char *)0);
	T("%.6s", (char *)0);
	T("%d", 0);
	T("%d", 42);
	T("%d", -42);
	T("%d", INT_MAX);
	T("%d", INT_MIN);
	T("%i", -42);
	T("%5d", 42);
	T("%5d", -42);
	T("%-5d", 42);
	T("%-5d", -42);
	T("%05d", 42);
	T("%05d", -42);
	T("%010d", INT_MIN);
	T("%-05d", 42);
	T("%.5d", 42);
	T("%.5d", -42);
	T("%.0d", 0);
	T("%.d", 0);
	T("%8.5d", 42);
	T("%-8.5d", 42);
	T("%8.5d", -42);
	T("%08.5d", 42);
	T("%+d", 42);
	T("%+d", -42);
	T("%+d", 0);
	T("% d", 42);
	T("% d", -42);
	T("%+ d", 42);
	T("%+5d", 42);
	T("% 5d", 42);
	T("%+05d", 42);
	T("%+05d", -42);
	T("% 05d", 42);
	T("%+.5d", 42);
	T("%-+8.5d", 42);
	T("%u", 0u);
	T("%u", UINT_MAX);
	T("%5u", 42u);
	T("%-5u", 42u);
	T("%05u", 42u);
	T("%.5u", 42u);
	T("%.0u", 0u);
	T("%8.5u", 42u);
	T("%x", 255u);
	T("%X", 255u);
	T("%x", 0u);
	T("%x", UINT_MAX);
	T("%#x", 255u);
	T("%#X", 255u);
	T("%#x", 0u);
	T("%5x", 255u);
	T("%-5x", 255u);
	T("%05x", 255u);
	T("%#5x", 255u);
	T("%#05x", 255u);
	T("%#-8x", 255u);
	T("%#08x", 255u);
	T("%.5x", 255u);
	T("%.0x", 0u);
	T("%#.0x", 0u);
	T("%#8.5x", 255u);
	T("%-#8.5x", 255u);
	T("%p", (void *)0xdeadbeef);
	T("%p", (void *)0);
	T("%20p", (void *)0xdeadbeef);
	T("%-20p", (void *)0xdeadbeef);
	T("%5p", (void *)0);
	T("%%");
	T("100%%");
	T("%%%%");
	T("hello");
	T("a%cb%sc%dd", 'x', "yz", 42);
	T("%5d|%-5d|%05d", 1, 2, 3);
	T("[%10s][%-10s]", "right", "left");
	T("%#x %#X %p", 255u, 255u, (void *)0xbeef);
	T("%--5d", 42);
	T("%-+ 05d", 42);

	printf("\nOK : %d / %d   KO : %d\n", ok, ok + ko, ko);
	return (ko != 0);
}
