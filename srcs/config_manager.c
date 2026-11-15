/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   config_manager.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ncanchel <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/15 14:12:02 by ncanchel          #+#    #+#             */
/*   Updated: 2026/11/15 16:08:42 by ncanchel         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../include/ft_printf.h"

void	config_init(t_cfg *config)
{
	config->idx = 0;
	config->len = 0;
	config->sign = FALSE;
	config->add_space = FALSE;
	config->hash = FALSE;
	config->zero = FALSE;
	config->align = FALSE;
	config->larg = 0;
	config->dot = FALSE;
	config->dot_value = 0;
	return ;
}

void	flags_getter(const char *str, t_cfg *cfg)
{
	while (!char_is_format(str[cfg->idx])
		&& !m_isdigit(str[cfg->idx]) && str[cfg->idx] != '.')
	{
		if (str[cfg->idx] == '+')
			cfg->sign = TRUE;
		else if (str[cfg->idx] == ' ')
			cfg->add_space = TRUE;
		else if (str[cfg->idx] == '#')
			cfg->hash = TRUE;
		else if (str[cfg->idx] == '0')
			cfg->zero = TRUE;
		else if (str[cfg->idx] == '-')
			cfg->align = TRUE;
		cfg->idx++;
	}
	if (m_isdigit(str[cfg->idx]))
		cfg->larg = m_atoi(str + cfg->idx, cfg);
	if (str[cfg->idx] == '.')
	{
		cfg->dot = TRUE;
		cfg->idx++;
		if (m_isdigit(str[cfg->idx]))
			cfg->dot_value = m_atoi(str + cfg->idx, cfg);
	}
	return ;
}

void	update_flags_priority(t_cfg *cfg)
{
	if (cfg->align == TRUE)
		cfg->zero = FALSE;
	if (cfg->dot == TRUE && cfg->zero == TRUE)
		cfg->zero = FALSE;
	if (cfg->sign == TRUE && cfg->add_space == TRUE)
		cfg->add_space = FALSE;
	return ;
}
