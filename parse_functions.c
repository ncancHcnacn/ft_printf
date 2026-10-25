/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parse_functions.c                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ncanchel <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/10/24 12:33:57 by ncanchel          #+#    #+#             */
/*   Updated: 2026/10/24 13:20:51 by ncanchel         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "ft_printf.h"

int	format_checker(const char c)
{
	unsigned int	i;
	char			*format_list;

	i = 0;
	format_list = "cspdiuxX%";
	while (format_list[i] != '\0')
		if (format_list[i++] == c)
			return (1);
	return (0);
}

int	escape_checker(const char c)
{
	unsigned int	i;
	char			*escape_list;

	i = 0;
	escape_list = "\\\"abcefnrtv%";
	while (escape_list[i] != '\0')
		if (escape_list[i++] == c)
			return (1);
	return (0);
}
/*
#include <stdio.h>
int	main(void)
{

}
*/
