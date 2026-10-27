/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_printf.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ncanchel <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/10/24 12:55:09 by ncanchel          #+#    #+#             */
/*   Updated: 2026/10/27 20:35:46 by ncanchel         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "ft_printf.h"

int	m_putchar(const char c)
{
	write(1, &c, 1);
	return (1);
}

int	format_exe(va_list args, const char c)
{
	if (c == 'c')
		return (m_putchar(va_arg(args, int)));
	if (c == 's')
		return (m_putstr(va_arg(args, char *)));
	if (c == '%')
		return (m_putchar('%'));
	if (c == 'd' || c == 'i')
		return (m_putnbr(va_arg(args, int)));
	if (c == 'u')
		return (m_putunnbr(va_arg(args, unsigned int)));
	if (c == 'x' || c == 'X')
		return (m_puthexa(c, va_arg(args, unsigned int)));
	if (c == 'p')
		return (m_putadr(va_arg(args, void *)));
	return (0);
}

int	ft_printf(const char *format, ...)
{
	va_list	args;
	int		len;

	len = 0;
	va_start(args, format);
	while (*format != '\0')
	{
		if (*format == '%' && *(format + 1))
		{
			len += format_exe(args, *(format + 1));
			format += 2;
		}
		else
			len += m_putchar(*(format++));
	}
	va_end(args);
	return (len);
}
/*
#include <stdio.h>
int	main(void)
{
	printf("--- FT ---\n");
	ft_printf("%d\n", 42);
	printf("--- LIB ---\n");
	printf("%d\n", 42);
}
*/
