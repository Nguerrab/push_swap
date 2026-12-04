/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   cr_main_U.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: nguerrab <nguerrab@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/03 11:38:40 by nguerrab          #+#    #+#             */
/*   Updated: 2026/12/03 11:38:42 by nguerrab         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../header/push_swap_bonus.h"

int	cr_isallnum(char *av)
{
	int	i;

	i = 0;
	while (av[i])
	{
		if ((av[i] < '0' || av[i] > '9') && av[i] != ' ')
		{
			if (av[i] != '+' && av[i] != '-')
				return (0);
		}
		i++;
	}
	return (1);
}

int	cr_isnum(char *av)
{
	int	i;

	i = 0;
	while (av[i])
	{
		if (av[i] >= '0' && av[i] <= '9')
			return (1);
		i++;
	}
	return (0);
}

void	cr_error(void)
{
	write(2, "Error\n", 6);
	exit(1);
}

int	cr_repetition(t_cr_ctr *s, int n, int *i)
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

void	cr_free_all(t_cr_ctr *s)
{
	cr_stack_free(s->a);
	cr_stack_free(s->b);
	free(s);
}
