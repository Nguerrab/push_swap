/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   small_input_handler.c                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: aisfi <marvin@42.fr>                       +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/28 16:09:22 by aisfi             #+#    #+#             */
/*   Updated: 2026/12/05 15:38:39 by nguerrab         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

static void	tree_nbr(t_ctr *s)
{
	int	f;
	int	se;
	int	t;

	f = s->a->arr[s->a->head];
	se = s->a->arr[(s->a->head + 1) % s->a->capacity];
	t = s->a->arr[(s->a->head + 2) % s->a->capacity];
	if (se > f && se > t && t > f)
	{
		sa(s);
		ra(s);
	}
	if (t > f && t > se && se < f)
		sa(s);
	if (se > f && se > t && f > t)
		rra(s);
	if (f > se && f > t && t > se)
		ra(s);
	if (f > se && f > t && t < se)
	{
		sa(s);
		rra(s);
	}
}

static void	four_nbr(t_ctr *s)
{
	int	min;

	min = min_rotation(s->a);
	move_to_min(min, s);
	pb(s);
	tree_nbr(s);
	pa(s);	
}

static	void	five_nbr(t_ctr *s)
{
	int	i;
	int	min;

	i = 0;
	while (i++ < 2)
	{
		min = min_rotation(s->a);
		move_to_min(min, s);
		pb(s);
	}
	tree_nbr(s);
	pa(s);
	pa(s);
}

int	small_nbr_sort(t_ctr *s)
{
	if (s->a->size < 6)
	{
		if (s->a->size == 2)
			sa(s);
		else if (s->a->size == 3)
			tree_nbr(s);
		else if (s->a->size == 4)
			four_nbr(s);
		else if (s->a->size == 5)
			five_nbr(s);
		return (1);
	}
	return (0);
}
