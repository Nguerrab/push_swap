/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_printf.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: nguerrab <nguerrab@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/02 12:15:56 by nguerrab          #+#    #+#             */
/*   Updated: 2026/11/29 19:22:17 by nguerrab         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../header/ft_printf.h"

static	int	help(const char *s, int *i, int *c)
{
	int	n;

	while (*s && *s != '%')
	{
		n = write(2, s, 1);
		(*i)++;
		s++;
		(*c)++;
		if (n == -1)
			return (-1);
	}
	return (0);
}

static	int	norm(const char *s, int *i, int *c, va_list arg)
{
	int	r;

	if (s[*i] == '%')
	{
		if (!s[*i + 1])
			return (-1);
		r = ft_manita(&s[*i], c, arg);
		if (r == -1)
			return (-1);
		else if (r == -2)
		{
			(*c) = (*c) + write(2, &s[*i], 1);
			(*i)++;
		}
		else
			(*i) = (*i) + 2;
	}
	else
	{
		if (help(&s[*i], i, c) == -1)
			return (-1);
	}
	return (1);
}

int	ft_printf(const char *format, ...)
{
	va_list		arg;
	int			i;
	int			c;

	if (format == NULL)
		return (-1);
	va_start(arg, format);
	i = 0;
	c = 0;
	while (format[i])
	{
		if (norm(format, &i, &c, arg) == -1)
		{
			va_end(arg);
			return (-1);
		}
	}
	va_end(arg);
	return (c);
}
