/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   m_putnbr.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ncanchel <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/15 13:13:54 by ncanchel          #+#    #+#             */
/*   Updated: 2026/11/18 23:37:26 by ncanchel         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../include/ft_printf.h"

int	m_putnbr(long long x, t_cfg *cfg)
{
	int	i;

	i = 0;
	if (x < 0)
	{
		i += m_putchar('-', cfg);
		x = -x;
	}
	if (x >= 10)
		i += m_putnbr((x / 10), cfg);
	i += m_putchar(((x % 10) + '0'), cfg);
	return (i);
}
