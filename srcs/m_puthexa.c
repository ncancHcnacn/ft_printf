/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   m_puthexa.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ncanchel <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/15 13:13:35 by ncanchel          #+#    #+#             */
/*   Updated: 2026/11/19 00:00:46 by ncanchel         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../include/ft_printf.h"

int	hash_printer(const char format, unsigned long x, t_cfg *cfg)
{
	int	i;

	if (x == 0)
	{
		cfg->hash = FALSE;
		return (0);
	}
	i = 0;
	if (format == 'x' && cfg->hash == TRUE)
	{
		i += b_putstr("0x");
		cfg->hash = FALSE;
		return (i);
	}
	else if (format == 'X' && cfg->hash == TRUE)
	{
		i += b_putstr("0X");
		cfg->hash = FALSE;
		return (i);
	}
	else
		return (0);
}

int	m_puthexa(const char format, unsigned long x, t_cfg *cfg)
{
	char		*hexa_base;
	int			i;

	hexa_base = base_selector(format);
	i = 0 + hash_printer(format, x, cfg);
	if (x >= 16)
		i += b_puthexa(format, (x / 16));
	i += b_putchar(hexa_base[x % 16]);
	return (i);
}
