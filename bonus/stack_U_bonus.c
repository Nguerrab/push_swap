/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   cr_stack_U.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: nguerrab <nguerrab@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/03 11:37:56 by nguerrab          #+#    #+#             */
/*   Updated: 2026/12/03 11:37:58 by nguerrab         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../header/push_swap_bonus.h"

t_cr_ctr	*cr_ctr_int(int cap)//*
{
	t_cr_ctr	*c;

	c = malloc(sizeof(t_cr_ctr));
	if (!c)
		cr_error();
	c->a = cr_stack_init(cap);
	if (!c->a)
	{
		free(c);
		cr_error();
	}
	c->b = cr_stack_init(cap);
	if (!c->b)
	{
		cr_stack_free(c->a);
		free(c);
		cr_error();
	}
	return (c);
}

t_cr_stack	*cr_stack_init(int cap)//*
{
	t_cr_stack	*s;

	s = malloc(sizeof(t_cr_stack));
	if (!s)
		return (NULL);
	s->arr = malloc(sizeof(int) * cap);
	if (!s->arr)
	{
		free(s);
		return (NULL);
	}
	s->capacity = cap;
	s->size = 0;
	s->head = 0;
	return (s);
}

void	cr_stack_shift_up(t_cr_stack *s)//valid
{
	int	tmp;

	if (s->size >= 2)
	{
		tmp = s->arr[s->head];
		s->arr[(s->head + s->size) % s->capacity] = tmp;
		s->head = (s->head + 1) % s->capacity;
	}
}

void	cr_stack_shift_down(t_cr_stack *s)//valid
{
	int	tmp;

	if (s->size >= 2)
	{
		tmp = s->arr[(s->head + s->size - 1) % s->capacity];
		s->head = (s->head - 1 + s->capacity) % s->capacity;
		s->arr[s->head] = tmp;
	}
}

int	cr_stack_is_sorted(t_cr_ctr *s)//valid
{
	int	i;
	int	first;
	int	second;

	i = 0;
	while (i < s->a->size - 1)
	{
		first = s->a->arr[(s->a->head + i) % s->a->capacity];
		second = s->a->arr[(s->a->head + i + 1) % s->a->capacity];
		if (first > second)
		{
			return (0);
		}
		i++;
	}
	return (1);
}
