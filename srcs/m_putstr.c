/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   m_putstr.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ncanchel <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/15 13:14:47 by ncanchel          #+#    #+#             */
/*   Updated: 2026/11/15 13:23:07 by ncanchel         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../include/ft_printf.h"

int	m_putstr(const char *str, t_cfg *cfg)
{
	int	i;

	(void)cfg;
	if (!str)
		return (m_putstr("(null)", cfg));
	i = 0;
	while (*str)
	{
		write(1, str++, 1);
		i++;
	}
	return (i);
}
