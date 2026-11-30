/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   push_swap.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: nguerrab <nguerrab@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/24 15:31:12 by nguerrab          #+#    #+#             */
/*   Updated: 2026/11/30 17:29:23 by aisfi            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../header/push_swap.h"

void	push_swap(t_ctr *s, int flag, float disorder, int bench)
{
	if (stack_is_sorted(s->a))
		return ;
	if (small_nbr_sort(s))
		return ;
	else if (flag == 0 || flag == 4)
	{
		s->adaptive = 1;
		if (disorder < 0.2)
			select_sort(s);
		else if (disorder >= 0.2 && disorder < 0.5)
			chunk_sort(s);
		else
			radix_sort(s);
	}
	else
	{
		if (flag == 1)
			select_sort(s);
		else if (flag == 2)
			chunk_sort(s);
		else
			radix_sort(s);
	}
	if (bench == 1)
		print_bench(s);
}
