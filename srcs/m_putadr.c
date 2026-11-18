/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   m_putadr.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ncanchel <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/15 13:12:55 by ncanchel          #+#    #+#             */
/*   Updated: 2026/11/18 23:43:01 by ncanchel         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../include/ft_printf.h"

int	m_putadr(void *adr, t_cfg *cfg)
{
	int		i;

	(void)cfg;
	i = 0;
	if (!adr)
		return (b_putstr("(nil)"));
	i += b_putstr("0x");
	i += b_puthexa('x', (unsigned long)adr);
	return (i);
}
