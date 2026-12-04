/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   bench_U.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: nguerrab <nguerrab@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/29 18:52:29 by nguerrab          #+#    #+#             */
/*   Updated: 2026/12/02 14:25:30 by nguerrab         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../header/push_swap.h"

void	ft_zero(t_ctr *s)
{
	s->strategy = NULL;
	s->total_ops = 0;
	s->disorder = 0;
	s->pa = 0;
	s->pb = 0;
	s->sa = 0;
	s->sb = 0;
	s->ss = 0;
	s->ra = 0;
	s->rb = 0;
	s->rr = 0;
	s->rra = 0;
	s->rrb = 0;
	s->rrr = 0;
}

void	ft_free_all(t_ctr *s, t_flag *f)
{
	stack_free(s->a);
	stack_free(s->b);
	free(f);
	free(s);
}

void	error_and_f(t_flag *f)
{
	free(f);
	error();
}

void	ft_bflag(t_flag *f)
{
	f->sm = 0;
	f->md = 0;
	f->cp = 0;
	f->bn = 0;
	f->ad = 0;
}

char	*ft_strdup(char *s)
{
	char	*result;
	int		i;
	int		l;

	l = ft_strlen(s);
	result = malloc(l + 1);
	if (!result)
		return (NULL);
	i = 0;
	while (s[i])
	{
		result[i] = s[i];
		i++;
	}
	result[i] = '\0';
	return (result);
}
