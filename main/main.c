/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: nguerrab <nguerrab@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/20 11:19:02 by nguerrab          #+#    #+#             */
/*   Updated: 2026/12/03 10:32:58 by nguerrab         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../header/push_swap.h"

static	void	find(char *av, int *c)
{
	int	i;

	i = 0;
	while (av[i])
	{
		while (av[i] == ' ')
			i++;
		if (av[i] == '-' || av[i] == '+')
			i++;
		if (av[i] >= '0' && av[i] <= '9')
		{
			(*c)++;
			while (av[i] >= '0' && av[i] <= '9')
				i++;
		}
		while (av[i] != ' ' && !(av[i] >= '0' && av[i] <= '9') && av[i])
			i++;
	}
}

static void	add_to(t_ctr *s, char *av, int *i, t_flag *f)
{
	if (!isallnum(av) || !isnum(av))
	{
		ft_free_all(s, f);
		error();
	}
	else
	{
		if (valid_add(av, s, i) == 0)
		{
			ft_free_all(s, f);
			error();
		}
	}
}

static	int	check_flag(int ac, char **av, t_flag *f)
{
	int	i;
	int	c;
	int	t;

	i = 1;
	c = 0;
	while (i < ac)
	{
		if (stor_flag(av[i], f))
			i++;
		else
		{
			find(av[i], &c);
			i++;
		}
	}
	t = f->sm + f->md + f->cp + f->ad;
	if (t > 1 || f->bn > 1 || ((t || f->bn) && ac < 3))
		error_and_f(f);
	if (t && f->bn && ac < 4)
		error_and_f(f);
	return (c);
}

static	void	check_input(int ac, char **av, t_flag *f, t_ctr *s)
{
	int	i;
	int	j;

	i = 1;
	j = 0;
	ft_bflag(f);
	while (i < ac)
	{
		if (stor_flag(av[i], f))
			i++;
		else
		{
			add_to(s, av[i], &j, f);
			i++;
		}
	}
}

int	main(int argc, char **argv)
{
	t_flag	*f;
	t_ctr	*s;
	int		c;

	s = NULL;
	if (argc < 2)
		return (0);
	f = cr_flag();
	c = check_flag(argc, argv, f);
	if (c == 0)
		error();
	s = ctr_int(c, f);
	check_input(argc, argv, f, s);
	push_swap(s, f, disorder(s->a));
	ft_free_all(s, f);
	return (0);
}
