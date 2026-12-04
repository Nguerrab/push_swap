/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   push_swap.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: nguerrab <nguerrab@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/24 15:31:12 by nguerrab          #+#    #+#             */
/*   Updated: 2026/12/03 09:48:21 by nguerrab         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../header/push_swap.h"

static	void	active_flag(t_ctr *s, t_flag *f)
{
	if (f->sm)
	{
		select_sort(s);
		s->strategy = ft_strdup("Simple / O(n²)");
	}
	else if (f->md)
	{
		chunk_sort(s);
		s->strategy = ft_strdup("Meduim / O(n√n)");
	}
	else
	{
		radix_sort(s);
		s->strategy = ft_strdup("Complex / O(nlog(n))");
	}
	if (f->bn)
		ft_bench(s);
}

static	void	adaptive_flag(t_ctr *s, t_flag *f)
{
	if (s->disorder < 0.2)
	{
		select_sort(s);
		s->strategy = ft_strdup("Adaptive / O(n²)");
	}
	else if (s->disorder >= 0.2 && s->disorder < 0.5)
	{
		chunk_sort(s);
		s->strategy = ft_strdup("Adaptive / O(n√n)");
	}
	else
	{
		radix_sort(s);
		s->strategy = ft_strdup("Adaptive / O(nlog(n))");
	}
	if (f->bn)
		ft_bench(s);
}

void	push_swap(t_ctr *s, t_flag *f, float disorder)
{
	int	t;

	t = f->sm + f->md + f->cp;
	s->disorder = disorder;
	if (t == 0 || f->ad == 1)
		adaptive_flag(s, f);
	else
		active_flag(s, f);
	free(s->strategy);
}
