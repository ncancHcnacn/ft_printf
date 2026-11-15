/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   m_putadr.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ncanchel <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/15 13:12:55 by ncanchel          #+#    #+#             */
/*   Updated: 2026/11/15 13:23:39 by ncanchel         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../include/ft_printf.h"

int	m_putadr(void *adr, t_cfg *cfg)
{
	int		i;

	(void)cfg;
	i = 0;
	if (!adr)
		return (m_putstr("(nil)", cfg));
	i += m_putstr("0x", cfg);
	i += m_puthexa('x', (unsigned long)adr, cfg);
	return (i);
}
