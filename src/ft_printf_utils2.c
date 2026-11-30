/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_printf_utils2.c                                 :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: aisfi <marvin@42.fr>                       +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/12 13:16:20 by aisfi             #+#    #+#             */
/*   Updated: 2026/11/30 13:56:05 by aisfi            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../header/ft_printf.h"

int	ft_putfloat(int fd, double d)
{
	int	m;
	int	n;
	int	b;

	b = 0;
	n = (int)d;
	m = (d - n) * 100;
	if (d < 0)
		m = -m;
	b += ft_putnbr(fd, n);
	b += write(fd, ".", 1);
	b += ft_putnbr(fd, m);
	return (b);
}
