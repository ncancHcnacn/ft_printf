/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_printf.h                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ncanchel <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/10/24 12:29:55 by ncanchel          #+#    #+#             */
/*   Updated: 2026/10/25 14:51:15 by ncanchel         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef FT_PRINTF_H
# define FT_PRINTF_H

//INCLUDES
# include <unistd.h>
# include <stdlib.h>
# include <stdarg.h>

//PRINTF PROTOTYPE
int		ft_printf(const char *format, ...);
//PRINT FUNCTIONS
void	m_putchar(const char c);
void	m_putstr(const char *str);
void	m_putnbr(const long long x);
void	m_puthexa(const char format, const long long x);
//PARSE FUNCTIONS
int		format_checker(const char c);
int		escape_checker(const char c);

#endif
