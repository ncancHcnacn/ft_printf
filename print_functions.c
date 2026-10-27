/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   print_functions.c                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ncanchel <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/10/24 11:20:31 by ncanchel          #+#    #+#             */
/*   Updated: 2026/10/27 18:59:23 by ncanchel         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "ft_printf.h"

int	m_putchar(const char c)
{
	write(1, &c, 1);
	return (1);
}

int	m_putstr(const char *str)
{
	int	i;

	if (!str)
	{
		write(1, "(null)", 6);
		return (6);
	}
	i = 0;
	while (*str)
	{
		write(1, str++, 1);
		i++;
	}
	return (i);
}

int	m_putnbr(long long x)
{
	int			i;

	i = 0;
	if (x < 0)
	{
		i = m_putchar('-');
		x = -x;
	}
	if (x >= 10)
		i += m_putnbr(x / 10);
	i += m_putchar((x % 10) + '0');
	return (i);
}

int	m_puthexa(const char format, unsigned int x)
{
	char		*hexa_base;
	int			i;

	i = 0;
	if (format == 'x')
	{
		hexa_base = "0123456789abcdef";
		if (x >= 16)
			i += m_puthexa(format, x / 16);
		i += m_putchar(hexa_base[x % 16]);
		return (i);
	}
	if (format == 'X')
	{
		hexa_base = "0123456789ABCDEF";
		if (x >= 16)
			i += m_puthexa(format, x / 16);
		i += m_putchar(hexa_base[x % 16]);
		return (i);
	}
	return (0);
}

int	m_putadr(void *adr)
{
	unsigned int	x;
	int				i;

	i = 0;
	if (!adr)
	{
		i += m_putstr("(nil)");
		return (i);
	}
	x = (unsigned long)adr;
	i += m_putstr("0x");
	i += m_puthexa('x', x);
	return (i);
}
