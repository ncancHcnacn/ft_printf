/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   m_putunnbr.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ncanchel <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/15 13:14:20 by ncanchel          #+#    #+#             */
/*   Updated: 2026/11/18 23:58:56 by ncanchel         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../include/ft_printf.h"

int	m_putunnbr(unsigned int x, t_cfg *cfg)
{
	int	i;

	(void)cfg;
	i = 0;
	if (x >= 10)
		i += b_putunnbr(x / 10);
	i += b_putchar((x % 10) + '0');
	return (i);
}
