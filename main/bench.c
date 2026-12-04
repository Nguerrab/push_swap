/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   bench.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: aisfi <marvin@42.fr>                       +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/28 17:40:28 by aisfi             #+#    #+#             */
/*   Updated: 2026/12/02 14:32:10 by nguerrab         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../header/push_swap.h"

void	ft_bench(t_ctr *s)
{
	s->total_ops = s->sa + s->sb + s->ss + s->pa + s->pb + s->ra + s->rb;
	s->total_ops = s->total_ops + s->rr + s->rra + s->rrb + s->rrr;
	ft_printf("[bench] disorder:  %f%%\n", s->disorder * 100);
	ft_printf("[bench] strategy:  %s\n", s->strategy);
	ft_printf("[bench] total_ops:  %d\n", s->total_ops);
	ft_printf("[bench] sa:  %d  sb:  %d  ss:  %d", s->sa, s->sb, s->ss);
	ft_printf("  pa:  %d  pb:  %d\n", s->pa, s->pb);
	ft_printf("[bench] ra:  %d  rb:  %d  rr:  %d", s->ra, s->rb, s->rr);
	ft_printf("  rra:  %d  rrb:  %d  rrr: %d \n", s->rra, s->rrb, s->rrr);
}
