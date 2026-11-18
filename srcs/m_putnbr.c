/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   m_putnbr.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ncanchel <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/15 13:13:54 by ncanchel          #+#    #+#             */
/*   Updated: 2026/11/18 23:58:41 by ncanchel         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../include/ft_printf.h"

int	m_putnbr(long long x, t_cfg *cfg)
{
	int	i;

	(void)cfg;
	i = 0;
	if (x < 0)
	{
		i += b_putchar('-');
		x = -x;
	}
	if (x >= 10)
		i += b_putnbr(x / 10);
	i += b_putchar((x % 10) + '0');
	return (i);
}
