/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_printf_utils.c                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: aisfi <marvin@42.fr>                       +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/12 11:44:51 by aisfi             #+#    #+#             */
/*   Updated: 2026/11/30 13:56:32 by aisfi            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../header/ft_printf.h"

int	ft_putchar(int fd, int c)
{
	unsigned char	d;

	d = c;
	return (write(fd, &d, 1));
}

int	ft_putstr(int fd, char *s)
{
	int	i;
	int	b;

	b = 0;
	i = 0;
	if (!s)
		return (write(fd, "(null)", 6));
	while (s[i])
		b += ft_putchar(fd, s[i++]);
	return (b);
}

int	ft_putnbr(int fd, int n)
{
	long	nb;
	int		b;

	b = 0;
	nb = n;
	if (nb == -2147483648)
		return (write(fd, "-2147483648", 11));
	if (nb < 0)
	{
		nb = -nb;
		b += write(fd, "-", 1);
	}
	if (nb >= 10)
	{
		b += ft_putnbr(fd, nb / 10);
		b += ft_putchar(fd, (nb % 10) + '0');
	}
	else
		b += ft_putchar(fd, (nb % 10) + '0');
	return (b);
}
