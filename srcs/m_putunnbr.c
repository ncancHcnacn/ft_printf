/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   m_putunnbr.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ncanchel <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/15 13:14:20 by ncanchel          #+#    #+#             */
/*   Updated: 2026/11/19 01:16:15 by ncanchel         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../include/ft_printf.h"

int	m_putunnbr(unsigned int x, t_cfg *cfg)
{
	int	nbr_len;
	int	zeros;
	int	pad;

	nbr_len = get_nbr_len(x);
	if (cfg->dot == TRUE && cfg->dot_value == 0 && x == 0)
		nbr_len = 0;
	zeros = 0;
	if (cfg->dot == TRUE && cfg->dot_value > nbr_len)
		zeros = cfg->dot_value - nbr_len;
	else if (cfg->zero == TRUE)
		zeros = cfg->larg - nbr_len;
	if (zeros < 0)
		zeros = 0;
	pad = cfg->larg - nbr_len - zeros;
	if (pad < 0)
		pad = 0;
	if (cfg->align == FALSE)
		put_pad(' ', pad);
	put_pad('0', zeros);
	if (nbr_len > 0)
		b_putunnbr(x);
	if (cfg->align == TRUE)
		put_pad(' ', pad);
	return (nbr_len + zeros + pad);
}
