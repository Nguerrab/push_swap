/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main_bonus.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: nguerrab <nguerrab@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/03 11:17:19 by nguerrab          #+#    #+#             */
/*   Updated: 2026/12/04 16:12:31 by nguerrab         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../header/push_swap_bonus.h"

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

static void	add_to(t_cr_ctr *s, char *av, int *i)
{
	if (!cr_isallnum(av) || !cr_isnum(av))
	{
		cr_free_all(s);
		cr_error();
	}
	else
	{
		if (cr_valid_add(av, s, i) == 0)
		{
			cr_free_all(s);
			cr_error();
		}
	}
}

static	void	check_input(int ac, char **av, t_cr_ctr *s)
{
	int	i;
	int	j;

	i = 1;
	j = 0;
	while (i < ac)
	{
		add_to(s, av[i], &j);
		i++;
	}
}

int	main(int argc, char **argv)
{
	t_cr_ctr	*s;
	int			c;
	int			i;

	s = NULL;
	i = 1;
	c = 0;
	if (argc < 2)
		return (0);
	while (i < argc)
	{
		find(argv[i], &c);
		i++;
	}
	if (c == 0)
		cr_error();
	s = cr_ctr_int(c);
	check_input(argc, argv, s);
	checker(s);
	cr_free_all(s);
	return (0);
}
