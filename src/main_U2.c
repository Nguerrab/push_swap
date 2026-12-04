/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main_U2.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: nguerrab <nguerrab@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/21 14:30:56 by nguerrab          #+#    #+#             */
/*   Updated: 2026/12/03 09:50:15 by nguerrab         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../header/push_swap.h"

int	repetition(t_ctr *s, int n, int *i)
{
	int	j;

	j = 0;
	while (j < (*i))
	{
		if (s->a->arr[j] == n)
			return (0);
		j++;
	}
	return (1);
}

int	stor_flag(char *argv, t_flag *f)//*
{
	if (ft_memcmp(argv, "--simple", ft_strlen(argv)) == 0)
		f->sm++;
	else if (ft_memcmp(argv, "--medium", ft_strlen(argv)) == 0)
		f->md++;
	else if (ft_memcmp(argv, "--complex", ft_strlen(argv)) == 0)
		f->cp++;
	else if (ft_memcmp(argv, "--adaptive", ft_strlen(argv)) == 0)
		f->ad++;
	else if (ft_memcmp(argv, "--bench", ft_strlen(argv)) == 0)
		f->bn++;
	else
		return (0);
	return (1);
}

t_flag	*cr_flag(void)//*
{
	t_flag	*f;

	f = malloc(sizeof(t_flag));
	if (!f)
		error();
	ft_bflag(f);
	return (f);
}
