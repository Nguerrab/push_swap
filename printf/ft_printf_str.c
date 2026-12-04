/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_printf_str.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: nguerrab <nguerrab@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/02 14:00:52 by nguerrab          #+#    #+#             */
/*   Updated: 2026/11/29 19:11:45 by nguerrab         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../header/ft_printf.h"

int	ft_printf_str(char *str, int *c)
{
	int	i;
	int	n;

	i = 0;
	if (str == NULL)
	{
		n = write(2, "(null)", 6);
		(*c) = (*c) + 6;
		return (n);
	}
	while (str[i])
	{
		n = write(2, &str[i], 1);
		if (n == -1)
			return (-1);
		i++;
		(*c)++;
	}
	return (0);
}
