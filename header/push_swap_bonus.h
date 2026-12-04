/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   push_swap_bonus.h                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: nguerrab <nguerrab@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/03 11:37:22 by nguerrab          #+#    #+#             */
/*   Updated: 2026/12/04 16:22:35 by nguerrab         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef PUSH_SWAP_BONUS_H
# define PUSH_SWAP_BONUS_H

# include <unistd.h>
# include <stdlib.h>
# include <limits.h>
# include "get_next_line_bonus.h"

typedef struct s_cr_stack
{
	int	*arr;
	int	capacity;
	int	head;
	int	size;
}	t_cr_stack;

typedef struct s_cr_ctr
{
	t_cr_stack	*a;
	t_cr_stack	*b;
}	t_cr_ctr;

t_cr_stack	*cr_stack_init(int cap);
t_cr_ctr	*cr_ctr_int(int cap);
void		checker(t_cr_ctr *s);
void		cr_pa(t_cr_ctr *s);
void		cr_pb(t_cr_ctr *s);
void		cr_sa(t_cr_ctr *s);
void		cr_sb(t_cr_ctr *s);
void		cr_ss(t_cr_ctr *s);
void		cr_ra(t_cr_ctr *s);
void		cr_rb(t_cr_ctr *s);
void		cr_rr(t_cr_ctr *s);
void		cr_rra(t_cr_ctr *s);
void		cr_rrb(t_cr_ctr *s);
void		cr_rrr(t_cr_ctr *s);
void		cr_stack_shift_up(t_cr_stack *s);
void		cr_stack_shift_down(t_cr_stack *s);
void		cr_stack_swap(t_cr_stack *s);
void		cr_stack_free(t_cr_stack *s);
void		cr_stack_push(int val, t_cr_stack *s);
void		cr_stack_pop(t_cr_stack *s, int *val);
void		cr_free_all(t_cr_ctr *s);
void		cr_error(void);
int			cr_isallnum(char *av);
int			cr_isnum(char *av);
int			cr_repetition(t_cr_ctr *s, int n, int *i);
int			cr_valid_add(char *av, t_cr_ctr *s, int *i);
int			cr_stack_is_sorted(t_cr_ctr *s);
int			cr_strlen(char *str);
int			cr_memcmp(void *s1, void *s2, int n);

#endif
