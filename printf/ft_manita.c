/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_manita.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: nguerrab <nguerrab@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/02 12:21:33 by nguerrab          #+#    #+#             */
/*   Updated: 2026/11/30 15:18:00 by nguerrab         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../header/ft_printf.h"

static	int	ret(int n)
{
	if (n == -1)
		return (-1);
	return (1);
}

int	ft_manita(const char	*str, int *c, va_list arg)
{
	int	i;
	int	n;

	i = 0;
	if (str[i + 1] == 'c')
		n = ft_printf_char(va_arg(arg, int), c);
	else if (str[i + 1] == 'f')
		n = ft_printf_float(va_arg(arg, double), c);
	else if (str[i + 1] == 's')
		n = ft_printf_str(va_arg(arg, char *), c);
	else if (str[i + 1] == 'd' || str[i + 1] == 'i')
		n = ft_printf_nbr(va_arg(arg, int), c);
	else if (str[i + 1] == '%')
	{
		n = write(2, "%", 1);
		(*c)++;
	}
	else
		return (-2);
	return (ret(n));
}
