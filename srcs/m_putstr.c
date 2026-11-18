/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   m_putstr.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ncanchel <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/15 13:14:47 by ncanchel          #+#    #+#             */
/*   Updated: 2026/11/18 23:14:08 by ncanchel         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../include/ft_printf.h"

int	m_putstr(const char *str, t_cfg *cfg)
{
	int	i;

	if (!str)
		return (m_putstr("(null)", cfg));
	i = 0;
	if (cfg->dot == TRUE)
	{
		while (i < cfg->dot_value)
		{
			write(1, str++, 1);
			i++;
		}
		return (i);
	}
	while (*str)
	{
		write(1, str++, 1);
		i++;
	}
	return (i);
}
