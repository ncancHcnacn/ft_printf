/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parse.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ncanchel <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/15 14:10:49 by ncanchel          #+#    #+#             */
/*   Updated: 2026/11/15 14:11:54 by ncanchel         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../include/ft_printf.h"

int	format_is_coming(const char *str, t_cfg *cfg)
{
	int	i;

	i = cfg->idx + 1;
	while (str[i] != '\0')
	{
		if (str[i] == 'c' || str[i] == 's' || str[i] == '%' || str[i] == 'd'
			|| str[i] == 'i' || str[i] == 'u' || str[i] == 'x'
			|| str[i] == 'X' || str[i] == 'p')
			return (1);
		i++;
	}
	return (0);
}

int	char_is_format(const char c)
{
	if (c == 'c' || c == 's' || c == '%' || c == 'd' || c == 'i' || c == 'i'
		|| c == 'u' || c == 'x' || c == 'X' || c == 'p')
		return (1);
	return (0);
}
