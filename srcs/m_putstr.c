/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   m_putstr.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ncanchel <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/15 13:14:47 by ncanchel          #+#    #+#             */
/*   Updated: 2026/11/19 00:18:19 by ncanchel         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../include/ft_printf.h"

int	put_n(char c, int n)
{
	int	i;

	i = 0;
	while (i < n)
	{
		write(1, &c, 1);
		i++;
	}
	return (n);
}

int	m_putstr(const char *str, t_cfg *cfg)
{
	int	len;
	int	pad;

	if (!str && cfg->dot == TRUE && cfg->dot_value < 6)
		str = "";
	else if (!str)
		str = "(null)";
	len = 0;
	while (str[len])
		len++;
	if (cfg->dot == TRUE && cfg->dot_value < len)
		len = cfg->dot_value;
	pad = cfg->larg - len;
	if (pad < 0)
		pad = 0;
	if (cfg->align == FALSE)
		put_n(' ', pad);
	write(1, str, len);
	if (cfg->align == TRUE)
		put_n(' ', pad);
	return (len + pad);
}
