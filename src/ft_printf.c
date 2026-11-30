/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_printf.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: aisfi <aisfi@student.1337.ma>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/12 10:08:33 by aisfi             #+#    #+#             */
/*   Updated: 2026/11/30 13:57:27 by aisfi            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../header/ft_printf.h"

static int	is_conv(char c)
{
	int	i;

	i = 0;
	while ("fcsd%"[i])
	{
		if ("fcsd%"[i] == c)
			return (1);
		i++;
	}
	return (0);
}

static int	check_negatif(int n)
{
	if (n < 0)
		return (-1);
	return (n);
}

static int	dispatch(int fd, int fmt, va_list *ap)
{
	if (fmt == 'c')
		return (ft_putchar(fd, va_arg(*ap, int)));
	else if (fmt == 's')
		return (ft_putstr(fd, va_arg(*ap, char *)));
	else if (fmt == 'd')
		return (ft_putnbr(fd, va_arg(*ap, int)));
	else if (fmt == 'f')
		return (ft_putfloat(fd, va_arg(*ap, double)));
	else if (fmt == '%')
		return (ft_putchar(fd, fmt));
	return (0);
}

static int	ft_printf_exe(int fd, const char *fmt, va_list *ap)
{
	int	i;
	int	n;

	i = 0;
	n = 0;
	while (fmt[i])
	{
		if (fmt[i] == '%' && fmt[i + 1] && is_conv(fmt[i + 1]))
		{
			i++;
			n += dispatch(fd, fmt[i], ap);
		}
		else if (fmt[i] == '%' && !is_conv(fmt[i + 1]))
			return (-1);
		else
			n += ft_putchar(fd, fmt[i]);
		i++;
	}
	return (n);
}

int	ft_printf(int fd, const char *fmt, ...)
{
	va_list		ap;
	int			n;

	n = 0;
	if (!fmt)
		return (-1);
	va_start(ap, fmt);
	n = ft_printf_exe(fd, fmt, &ap);
	va_end(ap);
	return (check_negatif(n));
}
