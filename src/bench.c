/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   bench.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: aisfi <marvin@42.fr>                       +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/29 19:29:12 by aisfi             #+#    #+#             */
/*   Updated: 2026/11/30 10:53:31 by aisfi            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../header/push_swap.h"
#include "../header/ft_printf.h"
void	print_bench(t_ctr *s)
{
	s->total_ops = s->sa + s->sb + s->ss + s->pa + s->pb + s->ra + s->rb;
	s->total_ops = s->total_ops + s->rr + s->rra + s->rrb + s->rrr;
	ft_printf(2,"[bench] disorder: %f%%\n", s->disorder * 100);
	ft_printf(2,"[bench] strategy: %s\n", s->strategy);
	ft_printf(2,"[bench] total_ops: %d\n", s->total_ops);
	ft_printf(2,"[bench] sa:  %d  sb:  %d  ", s->sa, s->sb);
	ft_printf(2,"ss:  %d  pa:  %d  pb:  %d\n", s->ss, s->pa, s->pb);
	ft_printf(2,"[bench] ra:  %d  rb:  %d  ", s->ra, s->rb);
	ft_printf(2,"rr:  %d  rra:  %d  ", s->rr, s->rra, s->rrb, s->rrr);
	ft_printf(2,"rrb:  %d  rrr: %d\n", s->rrb, s->rrr);
}
