/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   m_putstr.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ncanchel <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/15 13:14:47 by ncanchel          #+#    #+#             */
/*   Updated: 2026/11/19 00:37:31 by ncanchel         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../include/ft_printf.h"

int	m_strlen(const char *str)
{
	int	i;

	i = 0;
	while (str[i])
		i++;
	return (i);
}

int	put_pad(char c, int n)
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

	if (!str)
		str = "(null)";
	len = m_strlen(str);
	if (cfg->dot == TRUE && cfg->dot_value < len)
		len = cfg->dot_value;
	pad = cfg->larg - len;
	if (pad < 0)
		pad = 0;
	if (cfg->align == FALSE)
		put_pad(' ', pad);
	write(1, str, len);
	if (cfg->align == TRUE)
		put_pad(' ', pad);
	return (len + pad);
}
