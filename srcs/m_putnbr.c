/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   m_putnbr.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ncanchel <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/15 13:13:54 by ncanchel          #+#    #+#             */
/*   Updated: 2026/11/15 14:08:55 by ncanchel         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../include/ft_printf.h"

int	sign_printer(t_cfg *cfg)
{
	int	i;

	i = 0;
	if (cfg->sign == TRUE)
	{
		i += m_putchar('+', cfg);
		cfg->sign = FALSE;
	}
	return (i);
}

int	space_printer(t_cfg *cfg)
{
	int	i;

	i = 0;
	if (cfg->add_space == TRUE)
	{
		i += m_putchar(' ', cfg);
		cfg->add_space = FALSE;
	}
	return (i);
}

int	m_putnbr(long long x, t_cfg *cfg)
{
	int	i;

	i = 0;
	if (x < 0)
	{
		i += m_putchar('-', cfg);
		x = -x;
		cfg->sign = FALSE;
		cfg->add_space = FALSE;
	}
	i += sign_printer(cfg);
	i += space_printer(cfg);
	if (x >= 10)
		i += m_putnbr((x / 10), cfg);
	i += m_putchar(((x % 10) + '0'), cfg);
	return (i);
}
