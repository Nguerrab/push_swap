/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   checker_bonus.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: nguerrab <nguerrab@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/03 14:09:44 by nguerrab          #+#    #+#             */
/*   Updated: 2026/12/04 16:12:03 by nguerrab         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../header/push_swap_bonus.h"

int	cr_strlen(char *str)
{
	int	i;

	i = 0;
	while (str[i])
		i++;
	return (i);
}

int	cr_memcmp(void *s1, void *s2, int n)
{
	unsigned char	*c1;
	unsigned char	*c2;
	int				i;

	i = 0;
	if (s1 == s2)
		return (0);
	c1 = (unsigned char *)s1;
	c2 = (unsigned char *)s2;
	if (ft_strlen((char *)c1) != ft_strlen((char *)c2))
		return (-1);
	while (i < n)
	{
		if (c1[i] != c2[i])
			return (-1);
		i++;
	}
	return (0);
}

static	void	stor_op(char *op, t_cr_ctr *s)
{
	if (!cr_memcmp("pa", op, cr_strlen(op)))
		cr_pa(s);
	else if (!cr_memcmp("pb", op, cr_strlen(op)))
		cr_pb(s);
	else if (!cr_memcmp("sa", op, cr_strlen(op)))
		cr_sa(s);
	else if (!cr_memcmp("sb", op, cr_strlen(op)))
		cr_sb(s);
	else if (!cr_memcmp("ss", op, cr_strlen(op)))
		cr_ss(s);
	else if (!cr_memcmp("ra", op, cr_strlen(op)))
		cr_ra(s);
	else if (!cr_memcmp("rb", op, cr_strlen(op)))
		cr_rb(s);
	else if (!cr_memcmp("rr", op, cr_strlen(op)))
		cr_rr(s);
	else if (!cr_memcmp("rra", op, cr_strlen(op)))
		cr_rra(s);
	else if (!cr_memcmp("rrb", op, cr_strlen(op)))
		cr_rrb(s);
	else if (!cr_memcmp("rrr", op, cr_strlen(op)))
		cr_rrr(s);
	else
		cr_error();
}

void	checker(t_cr_ctr *s)
{
	char	*op;

	op = get_next_line(0);
	while (op)
	{
		stor_op(op, s);
		free(op);
		op = get_next_line(0);
	}
	if (cr_stack_is_sorted(s) && s->b->size == 0)
		write(1, "OK\n", 3);
	else
		write(1, "KO\n", 3);
}
