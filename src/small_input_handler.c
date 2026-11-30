/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   small_input_handler.c                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: aisfi <marvin@42.fr>                       +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/28 16:09:22 by aisfi             #+#    #+#             */
/*   Updated: 2026/11/30 17:30:15 by aisfi            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../header/push_swap.h"

static void	tree_nbr(t_ctr *s)//check
{
	int	f;
	int	se;
	int	t;

	f = s->a->arr[s->a->head];
	se = s->a->arr[(s->a->head + 1) % s->a->capacity];
	t = s->a->arr[(s->a->head + 2) % s->a->capacity];
	if (se > f && se > t && t > f)//132
	{
		sa(s);//312
		ra(s);
	}
	if (t > f && t > se && se < f)//213
		sa(s);
	if (se > f && se > t && f > t)//231
		rra(s);
	if (f > se && f > t && t > se)//312
		ra(s);
	if (f > se && f > t && t < se)//321
	{
		sa(s);
		rra(s);
	}
}
/*
static void	four_nbr(t_ctr *s)
{
	int	i;
	int	h;
	int	x;
	int	y;
	int	z;
	
	i = 0;
	while (i < s->a->size)
	{
		h = s->a->arr[s->a->head];
		z = s->a->arr[(s->a->head + 1) % s->a->capacity];
		if (stack_is_sorted(s->a))
			return ;
		if (h < z)
			sa(s);
		rra(s);
		i++;
	}
}

static void	five_nbr(t_ctr *s)
{
	int	i;
	int	n;
	int	h;
	int	y;
	int	z;
	
	i = 0;
	while (i < s->a->size)
	{
		h = s->a->arr[s->a->head];
		y = s->a->arr[(s->a->head + 2) % s->a->capacity];
		n = s->a->arr[(s->a->head + 4) % s->a->capacity];
		if (h > n)
			sa(s);
		rra(s);
		i++;
	}
}
*/
int	small_nbr_sort(t_ctr *s)
{
	t_stack	*a;
	int	i;
	
	a = s->a;
	if (s->a->size < 4)
	{
		if (a->size == 2)
			sa(s);
		else if (a->size == 3)
			tree_nbr(s);
		/*else if (a->size == 4)
			four_nbr(s);
		else if (a->size == 5)
			five_nbr(s);*/
		return (1);
	}
	return (0);
}
