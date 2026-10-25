/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_printf.h                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ncanchel <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/10/24 12:29:55 by ncanchel          #+#    #+#             */
/*   Updated: 2026/10/25 15:54:27 by ncanchel         ###   ########.fr       */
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
int	m_putchar(const char c);
int	m_putstr(const char *str);
int	m_putnbr(int x);
int	m_puthexa(const char format, int x);
int	m_putadr(void *ptr);
//PARSE FUNCTIONS
int		format_checker(const char c);
int		escape_checker(const char c);

#endif
