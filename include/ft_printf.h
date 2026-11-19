/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_printf.h                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ncanchel <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/15 12:19:24 by ncanchel          #+#    #+#             */
/*   Updated: 2026/11/19 01:16:51 by ncanchel         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef FT_PRINTF_H
# define FT_PRINTF_H
//INCLUDES
# include <unistd.h>
# include <stdlib.h>
# include <stdarg.h>
//DEFINES
# ifndef TRUE
#  define TRUE 1
# endif
# ifndef FALSE
#  define FALSE 0
# endif
//CONFIG
typedef struct s_cfg
{
	int			idx;		//INDEX
	int			len;		//LENGTH
	int			sign;		//SIGNE '+'
	int			add_space;	//SIGNE ' '
	int			hash;		//SIGNE '#'
	int			zero;		//SIGNE '0'
	int			align;		//SIGNE '-'
	int			larg;		//PREMIER ATOI
	int			dot;		//SIGNE '.'
	int			dot_value;	//SECOND ATOI
}				t_cfg;
//PRINTF PROTOTYPE
int		ft_printf(const char *format, ...);
//PRINT FUNCTIONS
int		m_putchar(const char c, t_cfg *cfg);
int		m_putstr(const char *str, t_cfg *cfg);
int		m_putnbr(long long x, t_cfg *cfg);
int		m_puthexa(const char format, unsigned long x, t_cfg *cfg);
int		m_putadr(void *ptr, t_cfg *cfg);
int		m_putunnbr(unsigned int x, t_cfg *cfg);
//BASE PRINT FUNCTIONSa
int		b_putchar(const char c);
int		b_putstr(const char *str);
int		b_putnbr(long long x);
int		b_puthexa(const char format, unsigned long x);
int		b_putadr(void *ptr);
int		b_putunnbr(unsigned int x);
//PARSING
int		format_is_coming(const char *str, t_cfg *cfg);
int		char_is_format(const char c);
//CONFIG MANAGER
void	config_init(t_cfg *config);
void	config_reset(t_cfg *config);
void	flags_getter(const char *str, t_cfg *cfg);
void	update_flags_priority(t_cfg *cfg);
//UTILS
int		get_nbr_len(long long x);
int		m_atoi(const char *nptr, t_cfg *cfg);
int		m_isdigit(const char c);
char	*base_selector(const char c);
int		put_pad(char c, int n);
#endif
