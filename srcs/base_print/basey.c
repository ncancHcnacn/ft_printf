/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   basey.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ncanchel <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/18 23:26:24 by ncanchel          #+#    #+#             */
/*   Updated: 2026/11/18 23:43:32 by ncanchel         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../include/ft_printf.h"

int	b_putunnbr(unsigned int x)
{
	int	i;

	i = 0;
	if (x >= 10)
		i += b_putunnbr(x / 10);
	i += b_putchar((x % 10) + '0');
	return (i);
}

int	b_putnbr(long long x)
{
	int	i;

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
