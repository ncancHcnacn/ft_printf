/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_printf.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ncanchel <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/10/24 12:55:09 by ncanchel          #+#    #+#             */
/*   Updated: 2026/10/25 15:18:28 by ncanchel         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "ft_printf.h"

int	ft_printf(const char *format, ...)
{
	va_list	args;

	va_start(args, format);
	while (*format)
	{
		if (escape_checker(*format) || format_checker(*format))
		{
			m_printargs(const char c);
			format++;
		}
		else
		{
			m_putchar(*format);
		}
		format++;
	}
	va_end(args);
	// DOIT RETURN STRLEN DU PRINT
}

#include <stdio.h>
int	main(void)
{

}
