/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   cr_op_stack_r.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: nguerrab <nguerrab@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/03 11:17:46 by nguerrab          #+#    #+#             */
/*   Updated: 2026/12/03 15:51:01 by nguerrab         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../header/push_swap_bonus.h"

void	cr_ra(t_cr_ctr *s)//valid
{
	cr_stack_shift_up(s->a);
}

void	cr_rb(t_cr_ctr *s)//valid
{
	cr_stack_shift_up(s->b);
}

void	cr_rr(t_cr_ctr *s)//valid
{
	cr_stack_shift_up(s->a);
	cr_stack_shift_up(s->b);
}

void	cr_rra(t_cr_ctr *s)//valid
{
	cr_stack_shift_down(s->a);
}

void	cr_rrb(t_cr_ctr *s)//valid
{
	cr_stack_shift_down(s->b);
}
