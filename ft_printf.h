/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_printf.h                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ncanchel <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/10/24 12:29:55 by ncanchel          #+#    #+#             */
/*   Updated: 2026/10/27 20:22:11 by ncanchel         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef FT_PRINTF_H
# define FT_PRINTF_H

//INCLUDES
# include <unistd.h>
# include <stdlib.h>
# include <stdarg.h>

//PRINTF PROTOTYPE
int	ft_printf(const char *format, ...);
//PRINT FUNCTIONS
int	m_putchar(const char c);
int	m_putstr(const char *str);
int	m_putnbr(long long x);
int	m_puthexa(const char format, unsigned long x);
int	m_putadr(void *ptr);
//PRINT FUNCTIONS2
int	m_putunnbr(unsigned int x);
//PRINT MANAGEMENT
int	format_exe(va_list args, const char c);

#endif
