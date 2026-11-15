/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   m_putchar.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ncanchel <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/15 13:12:07 by ncanchel          #+#    #+#             */
/*   Updated: 2026/11/15 16:10:36 by ncanchel         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../include/ft_printf.h"

int	print_space(t_cfg *cfg)
{
	int	i;

	i = 0;
	while (i < cfg->larg - 1)
		i += m_putchar(' ', cfg);
	return (i);
}

int	m_putchar(const char c, t_cfg *cfg)
{
	int	i;

	i = 0;
	if (cfg->zero == TRUE && cfg->larg > 1)
	{
		cfg->zero = FALSE;
		i += print_space(cfg);
	}
	write(1, &c, 1);
	if (cfg->align == TRUE && cfg->larg > 1)
	{
		cfg->align = FALSE;
		i += print_space(cfg);
	}
	return (i + 1);
}
