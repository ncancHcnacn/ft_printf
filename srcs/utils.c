/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   utils.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ncanchel <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/15 14:26:30 by ncanchel          #+#    #+#             */
/*   Updated: 2026/11/15 15:24:18 by ncanchel         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../include/ft_printf.h"

int	get_nbr_len(long long x)
{
	int	len;

	if (x == 0)
		return (1);
	len = 0;
	if (x < 0)
	{
		len += 1;
		x = -x;
	}
	while (x > 0)
	{
		x /= 10;
		len++;
	}
	return (len);
}

int	m_atoi(const char *nptr, t_cfg *cfg)
{
	int	result;
	int	sign;

	result = 0;
	sign = 1;
	while (nptr[cfg->idx] == ' ' || nptr[cfg->idx] == '\f'
		|| nptr[cfg->idx] == '\n'
		|| nptr[cfg->idx] == '\r' || nptr[cfg->idx] == '\t'
		|| nptr[cfg->idx] == '\v')
		cfg->idx++;
	while (nptr[cfg->idx] >= '0' && nptr[cfg->idx] <= '9')
	{
		result = result * 10 + (nptr[cfg->idx] - '0');
		cfg->idx++;
	}
	return (result * sign);
}

int	m_isdigit(const char c)
{
	if (c >= '0' && c <= '9')
		return (1);
	return (0);
}
