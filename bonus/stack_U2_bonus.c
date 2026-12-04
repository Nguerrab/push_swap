/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   cr_stack_U2.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: nguerrab <nguerrab@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/03 11:38:11 by nguerrab          #+#    #+#             */
/*   Updated: 2026/12/03 15:51:38 by nguerrab         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../header/push_swap_bonus.h"

void	cr_stack_swap(t_cr_stack *s)//valid
{
	int	tmp;

	if (s->size >= 2)
	{
		tmp = s->arr[s->head];
		s->arr[s->head] = s->arr[(s->head + 1) % s->capacity];
		s->arr[(s->head + 1) % s->capacity] = tmp;
	}
}

void	cr_stack_free(t_cr_stack *s)//valid
{
	if (!s)
		return ;
	free(s->arr);
	free(s);
}

void	cr_stack_pop(t_cr_stack *s, int *val)
{
	if (s->size == 0)
		return ;
	*val = s->arr[s->head];
	s->head = (s->head + 1) % s->capacity;
	s->size--;
}

void	cr_rrr(t_cr_ctr *s)//valide
{
	cr_stack_shift_down(s->a);
	cr_stack_shift_down(s->b);
}

void	cr_stack_push(int val, t_cr_stack *s)//3amrha fial
{
	if (s->size < s->capacity)
	{
		s->head = (s->head - 1 + s->capacity) % s->capacity;
		s->arr[s->head] = val;
		s->size++;
	}
}
