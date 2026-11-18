/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   m_putchar.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ncanchel <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/15 13:12:07 by ncanchel          #+#    #+#             */
/*   Updated: 2026/11/18 23:06:26 by ncanchel         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../include/ft_printf.h"

int	m_putchar(const char c, t_cfg *cfg)
{
	int	i;

	i = 0;
	while (cfg->align == FALSE && i < cfg->larg - 1)
	{
		write(1, " ", 1);
		i++;
	}
	write(1, &c, 1);
	while (cfg->align == TRUE && i < cfg->larg - 1)
	{
		write(1, " ", 1);
		i++;
	}
	return (i + 1);
}
