/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   print_functions.c                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ncanchel <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/10/24 11:20:31 by ncanchel          #+#    #+#             */
/*   Updated: 2026/10/24 13:28:29 by ncanchel         ###   ########.fr       */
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

#include <stdio.h>
int	main(void)
{
	m_putchar('c');
	m_putchar('\n');
	m_putstr("Hello World");
	m_putchar('\n');
	m_putnbr(-7444444444);
	printf("\n");
	m_putchar('\n');
	m_puthexa('X', 42);
	m_putchar('\n');
	m_puthexa('x', 42);
	printf("\n%x", 42);
	printf("\n%X", 42);
}
