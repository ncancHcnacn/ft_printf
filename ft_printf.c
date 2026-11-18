/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_printf.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ncanchel <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/15 12:23:04 by ncanchel          #+#    #+#             */
/*   Updated: 2026/11/18 23:13:45 by ncanchel         ###   ########.fr       */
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
		{
			write(1, &str[cfg.idx], 1);
			cfg.len++;
		}
		cfg.idx++;
	}
	va_end(args);
	return (cfg.len);
}

int	main(void)
{
	ft_printf("MON PRINTF = %.5s\n", "Hello World");
	printf("ORG PRINTF = %.5s\n", "Hello World");
}
