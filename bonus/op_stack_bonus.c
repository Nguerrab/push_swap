/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   cr_op_stack.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: nguerrab <nguerrab@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/03 11:17:34 by nguerrab          #+#    #+#             */
/*   Updated: 2026/12/03 15:49:20 by nguerrab         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../header/push_swap_bonus.h"

void	cr_pa(t_cr_ctr *s)//valide
{
	int	val;

	if (s->a->size >= s->a->capacity || s->b->size < 1)
		return ;
	cr_stack_pop(s->b, &val);
	cr_stack_push(val, s->a);
}

void	cr_pb(t_cr_ctr *s)//valide
{
	int	val;

	if (s->b->size >= s->b->capacity || s->a->size < 1)
		return ;
	cr_stack_pop(s->a, &val);
	cr_stack_push(val, s->b);
}

void	cr_sa(t_cr_ctr *s)//valid
{
	if (s->a->size < 2)
		return ;
	cr_stack_swap(s->a);
}

void	cr_sb(t_cr_ctr *s)//valid
{
	if (s->b->size < 2)
		return ;
	cr_stack_swap(s->b);
}

void	cr_ss(t_cr_ctr *s)//valid
{
	if (s->a->size < 2 && s->b->size < 2)
		return ;
	cr_stack_swap(s->a);
	cr_stack_swap(s->b);
}
