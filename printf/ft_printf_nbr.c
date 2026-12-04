/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_printf_nbr.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: nguerrab <nguerrab@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/02 14:02:37 by nguerrab          #+#    #+#             */
/*   Updated: 2026/11/29 19:11:26 by nguerrab         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../header/ft_printf.h"

static int	print(long nb, int *c)
{
	char	cc;
	int		n;

	if (nb < 0)
	{
		write(2, "-", 1);
		(*c)++;
		nb = -nb;
	}
	if (nb >= 10)
		print(nb / 10, c);
	cc = (nb % 10) + '0';
	n = write(2, &cc, 1);
	(*c)++;
	return (n);
}

int	ft_printf_nbr(int n, int *c)
{
	long	nb;

	nb = (long)n;
	return (print(nb, c));
}
