/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   basex.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ncanchel <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/18 23:25:26 by ncanchel          #+#    #+#             */
/*   Updated: 2026/11/19 00:00:03 by ncanchel         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../include/ft_printf.h"

int	b_puthexa(const char format, unsigned long x)
{
	char		*hexa_base;
	int			i;

	hexa_base = base_selector(format);
	i = 0;
	if (x >= 16)
		i += b_puthexa(format, (x / 16));
	i += b_putchar(hexa_base[x % 16]);
	return (i);
}

int	b_putchar(const char c)
{
	write(1, &c, 1);
	return (1);
}

int	b_putstr(const char *str)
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

int	b_putadr(void *adr)
{
	int		i;

	i = 0;
	if (!adr)
		return (b_putstr("(nil)"));
	i += b_putstr("0x");
	i += b_puthexa('x', (unsigned long)adr);
	return (i);
}
