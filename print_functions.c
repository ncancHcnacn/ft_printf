/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   print_functions.c                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ncanchel <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/10/24 11:20:31 by ncanchel          #+#    #+#             */
/*   Updated: 2026/10/25 14:39:58 by ncanchel         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "ft_printf.h"

void	m_putchar(const char c)
{
	write(1 , &c, 1);
	return ;
}

void	m_putstr(const char *str)
{
	while (*str)
		write(1 , str++, 1);
	return ;
}

void	m_putnbr(const long long x)
{
	long long	nbr;

	nbr = x;
	if (nbr < 0)
	{
		write(1 , "-", 1);
		nbr = -nbr;
	}
	if (nbr > 10)
		m_putnbr(nbr / 10);
	m_putchar((nbr % 10) + '0');
	return ;
}

void	m_puthexa(const char format, const long long x)
{
	long long	nbr;
	char		*hexa_base;

	nbr = x;
	if (format == 'x')
	{
		hexa_base = "0123456789abcdef";
		if (nbr > 16)
			m_puthexa(format, nbr / 16);
		m_putchar(hexa_base[nbr % 16]);
		return ;
	}
	if (format == 'X')
	{
		hexa_base = "0123456789ABCDEF";
		if (nbr > 16)
			m_puthexa(format, nbr / 16);
		m_putchar(hexa_base[nbr % 16]);
		return ;
	}
}

void	m_putadr(void *adr)
{
	unsigned long	x;

	if (!adr)
	{
		write(1, "(nil)", 5);
		return ;
	}
	x = (unsigned long)adr;
	write(1, "0x", 2);
	m_puthexa('x', x);
	return ;
}

#include <stdio.h>
int	main(void)
{
	m_putadr(ok);
}
