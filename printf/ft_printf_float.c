/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_printf_float.c                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: nguerrab <nguerrab@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/29 17:55:16 by nguerrab          #+#    #+#             */
/*   Updated: 2026/11/29 19:11:03 by nguerrab         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../header/ft_printf.h"

int	ft_printf_float(float nb, int *c)
{
	int	number;
	int	poin;

	number = (int)nb;
	poin = (int)((nb - number) * 100);
	(*c) = ft_printf_nbr(number, c);
	(*c) = (*c) + write(2, ".", 1);
	(*c) = (*c) + ft_printf_nbr(poin, c);
	return (1);
}
