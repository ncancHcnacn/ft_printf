/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_printf.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ncanchel <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/10/24 12:55:09 by ncanchel          #+#    #+#             */
/*   Updated: 2026/10/27 23:54:09 by ncanchel         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "ft_printf.h"

int	m_putchar(const char c)
{
	write(1, &c, 1);
	return (1);
}

int	format_exe(va_list args, const char c)
{
	if (c == 'c')
		return (m_putchar(va_arg(args, int)));
	if (c == 's')
		return (m_putstr(va_arg(args, char *)));
	if (c == '%')
		return (m_putchar('%'));
	if (c == 'd' || c == 'i')
		return (m_putnbr(va_arg(args, int)));
	if (c == 'u')
		return (m_putunnbr(va_arg(args, unsigned int)));
	if (c == 'x' || c == 'X')
		return (m_puthexa(c, va_arg(args, unsigned int)));
	if (c == 'p')
		return (m_putadr(va_arg(args, void *)));
	return (0);
}

int	ft_printf(const char *format, ...)
{
	va_list	args;
	int		len;

	len = 0;
	va_start(args, format);
	while (*format != '\0')
	{
		if (*format == '%' && *(format + 1))
		{
			len += format_exe(args, *(format + 1));
			format += 2;
		}
		else
			len += m_putchar(*(format++));
	}
	va_end(args);
	return (len);
}

/*
#include <stdio.h>
#include <limits.h>
#include <stdlib.h>
#include "ft_printf.h"

#define T(...) \
	do { \
		int	a_; \
		int	b_; \
		printf("printf    : |"); \
		fflush(stdout); \
		a_ = printf(__VA_ARGS__); \
		fflush(stdout); \
		printf("| (%d)\n", a_); \
		printf("ft_printf : |"); \
		fflush(stdout); \
		b_ = ft_printf(__VA_ARGS__); \
		printf("| (%d)\n", b_); \
		if (a_ != b_) \
			printf("  --> RETOUR DIFFERENT !\n"); \
		printf("\n"); \
		fflush(stdout); \
	} while (0)

#define TITLE(s) printf("\n========== %s ==========\n\n", s)

int	main(void)
{
	int		x = 42;
	char	*s = "string";
	char	*nul = NULL;

	TITLE("TEXTE");
	T("");
	T("Hello World");
	T("Hello World\n");
	T("Salut\tla\tmaison");
	T("    espaces    ");

	TITLE("%c");
	T("%c", 'a');
	T("%c", 'Z');
	T("%c", '0');
	T("%c", ' ');
	T("%c", '\n');
	T("%c", '%');
	T("%c", 0);
	T("%c", 127);
	T("%c", 255);
	T("%c", -1);
	T("%c", 256 + 'A');
	T("[%c]", 'a');
	T("[%c]", 0);
	T("%c%c%c", 'a', 'b', 'c');
	T("%c %c %c", '4', '2', '!');
	T("%c%c%c", 0, 0, 0);
	T("a%cb%cc", '1', '2');

	TITLE("%s");
	T("%s", "Hello World");
	T("%s", "");
	T("[%s]", "");
	T("%s", nul);
	T("[%s]", nul);
	T("%s", s);
	T("%s", " ");
	T("%s", "%d");
	T("%s", "%%");
	T("%s", "100%");
	T("%s %s", "Hello", "World");
	T("%s%s%s", "a", "b", "c");
	T("%s%s", "", "x");
	T("%s|%s|%s", "x", nul, "y");
	T("%s%s", nul, nul);
	T("Hello %s, bienvenue !\n", "Nicolas");
	T("%s", "accents: \xc3\xa9\xc3\xa0\xc3\xb9");
	T("%s", "une chaine un peu plus longue pour tester l'ecriture, avec "
		"plein de caracteres pour etre sur que tout passe bien.");

	TITLE("%p");
	T("%p", &x);
	T("%p", s);
	T("%p", (void *)0);
	T("%p", NULL);
	T("%p", (void *)1);
	T("%p", (void *)15);
	T("%p", (void *)16);
	T("%p", (void *)255);
	T("%p", (void *)0xdeadbeef);
	T("%p", (void *)0x1234567890abcdef);
	T("%p", (void *)LONG_MAX);
	T("%p", (void *)LONG_MIN);
	T("%p", (void *)ULONG_MAX);
	T("%p", (void *)-1);
	T("[%p]", &x);
	T("%p %p", &x, s);
	T("%p %p", NULL, NULL);
	T("ptr = %p\n", &x);

	TITLE("%d");
	T("%d", 0);
	T("%d", 1);
	T("%d", -1);
	T("%d", 9);
	T("%d", 10);
	T("%d", -10);
	T("%d", 42);
	T("%d", -42);
	T("%d", 100);
	T("%d", 1000);
	T("%d", 123456789);
	T("%d", -123456789);
	T("%d", INT_MAX);
	T("%d", INT_MIN);
	T("%d", INT_MAX - 1);
	T("%d", INT_MIN + 1);
	T("%d", 'a');
	T("[%d]", 42);
	T("%d%d", 1, 2);
	T("%d %d %d", 1, -2, 3);
	T("Il y a %d pommes\n", 3);

	TITLE("%i");
	T("%i", 0);
	T("%i", 1);
	T("%i", -1);
	T("%i", 42);
	T("%i", -42);
	T("%i", 1000000);
	T("%i", -1000000);
	T("%i", INT_MAX);
	T("%i", INT_MIN);
	T("[%i]", 0);
	T("%i %i", 1, 2);
	T("%i%d", 42, -42);

	TITLE("%u");
	T("%u", 0);
	T("%u", 1);
	T("%u", 9);
	T("%u", 10);
	T("%u", 42);
	T("%u", 100);
	T("%u", 123456789);
	T("%u", INT_MAX);
	T("%u", UINT_MAX);
	T("%u", UINT_MAX - 1);
	T("%u", -1);
	T("%u", -42);
	T("%u", INT_MIN);
	T("%u", 3000000000u);
	T("[%u]", 42);
	T("%u %u", 0, UINT_MAX);

	TITLE("%x");
	T("%x", 0);
	T("%x", 1);
	T("%x", 9);
	T("%x", 10);
	T("%x", 15);
	T("%x", 16);
	T("%x", 42);
	T("%x", 255);
	T("%x", 256);
	T("%x", 4095);
	T("%x", 65535);
	T("%x", 0xabcdef);
	T("%x", 0xdeadbeef);
	T("%x", INT_MAX);
	T("%x", INT_MIN);
	T("%x", UINT_MAX);
	T("%x", -1);
	T("%x", -42);
	T("[%x]", 255);
	T("0x%x", 255);
	T("%x %x", 0xa, 0xb);

	TITLE("%X");
	T("%X", 0);
	T("%X", 1);
	T("%X", 10);
	T("%X", 15);
	T("%X", 16);
	T("%X", 42);
	T("%X", 255);
	T("%X", 256);
	T("%X", 0xabcdef);
	T("%X", 0xdeadbeef);
	T("%X", INT_MAX);
	T("%X", INT_MIN);
	T("%X", UINT_MAX);
	T("%X", -1);
	T("[%X]", 255);
	T("%x %X", 0xabc, 0xabc);
	T("0X%X", 255);

	TITLE("%%");
	T("%%");
	T("%%%%");
	T("%%%%%%");
	T("100%%");
	T("%% de reduction");
	T("a%%b%%c");
	T("%%c %%s %%d");
	T("%%%c", 'x');
	T("%c%%", 'x');
	T("%%%s%%", "mid");
	T("%%%d%%", 42);
	T("%d%%", 50);
	T("%x%%", 255);

	TITLE("MELANGES");
	T("%c%s%d%i%u%x%X%%", 'a', "b", 1, 2, 3, 10, 11);
	T("%c %s %p %d %i %u %x %X %%", 'a', "str", &x, -1, -2, 3, 255, 255);
	T("%s=%d (0x%x)", "answer", 42, 42);
	T("%d %s %c %u", -5, "mid", 'z', 5);
	T("%c%c%c%s%s%s", 'a', 'b', 'c', "d", "e", "f");
	T("%d%d%d%d%d%d%d%d", 1, 2, 3, 4, 5, 6, 7, 8);
	T("%x%X%x%X", 10, 10, 11, 11);
	T("%p %s %p", &x, s, s);
	T("%s %p %c", nul, NULL, 0);
	T("%%d = %d, %%s = %s", 42, "hello");
	T("|%c|%s|%p|%d|%i|%u|%x|%X|%%|", 'A', "B", NULL, 1, 2, 3, 4, 5);
	T("Le caractere '%c' a pour code %d (0x%x)\n", 'A', 'A', 'A');
	T("%s a %d ans et habite a %s\n", "Paul", 30, "Paris");
	T("%d,%d,%d,%d", INT_MIN, INT_MAX, 0, -1);
	T("%u,%u,%u,%u", 0, 1, UINT_MAX, INT_MAX);
	T("%x,%x,%X,%X", INT_MIN, INT_MAX, INT_MIN, INT_MAX);
	T("a%sb%dc%xd%Xe%uf%cg%ph", "1", 2, 3, 4, 5, '6', (void *)7);

	TITLE("TRES LONG");
	{
		char	*big = malloc(5001);
		int		i;

		for (i = 0; i < 5000; i++)
			big[i] = 'A' + (i % 26);
		big[5000] = '\0';
		T("%s", big);
		free(big);
	}
	return (0);
}
*/
