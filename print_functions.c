/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   print_functions.c                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ncanchel <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/10/24 11:20:31 by ncanchel          #+#    #+#             */
/*   Updated: 2026/10/25 16:02:35 by ncanchel         ###   ########.fr       */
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

	i = 0;
	while (*str)
	{
		write(1, str++, 1);
		i++;
	}
	return (i);
}

int	m_putnbr(int x) //CHECK ET FIX LE INT MAX
{
	int			i;
	long		nbr;

	nbr = x;
	i = 0;
	if (nbr < 0)
	{
		i = m_putchar('-');
		nbr = -nbr;
	}
	if (nbr > 10)
	{
		i += m_putnbr((nbr / 10));
	}
	i += m_putchar((nbr % 10) + '0');
	return (i);
}

int	m_puthexa(const char format, int x)
{
	long long	nbr;
	char		*hexa_base;
	int			i;

	nbr = x;
	i = 0;
	if (format == 'x')
	{
		hexa_base = "0123456789abcdef";
		if (nbr > 16)
			i += m_puthexa(format, nbr / 16);
		i += m_putchar(hexa_base[nbr % 16]);
		return (i);
	}
	if (format == 'X')
	{
		hexa_base = "0123456789ABCDEF";
		if (nbr > 16)
			i += m_puthexa(format, nbr / 16);
		i += m_putchar(hexa_base[nbr % 16]);
		return (i);
	}
	return (0);
}

int	m_putadr(void *adr)
{
	unsigned long	x;
	int				i;

	i = 0;
	if (!adr)
	{
		write(1, "(nil)", 5);
		i = 5;
		return (i);
	}
	x = (unsigned long)adr;
	i += m_putstr("0x");
	i += m_puthexa('x', x);
	return (i);
}
