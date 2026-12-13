/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: sabzakh <marvin@42.fr>                     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/11 20:16:21 by sabzakh           #+#    #+#             */
/*   Updated: 2026/12/12 15:10:04 by sabzakh          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

static int	select_strategy(int strat, double dis)
{
	if (strat != STRATEGY_ADAPTIVE)
		return (strat);
	if (dis < 0.2)
		return (STRATEGY_SIMPLE);
	if (dis < 0.5)
		return (STRATEGY_MEDIUM);
	return (STRATEGY_COMPLEX);
}

static void	dispatch(t_ps *ps, int size)
{
	if (size == 2)
		sort_two(ps);
	else if (size == 3)
		sort_three(ps);
	else if (ps->picked == STRATEGY_MEDIUM)
		sort_medium(ps); //to be changed later
	else if (ps->picked == STRATEGY_COMPLEX)
		sort_complex(ps);
	else
		sort_simple(ps);
}

int	push_swap(t_ps *ps)
{
	double	dis;

	if (!ps->a)
		return (0);
	dis = disorder(ps->a);
	ps->picked = select_strategy(ps->strat, dis);
	if (!is_sorted(ps->a))
		dispatch(ps, stack_size(ps->a));
	if (ps->bench)
		print_bench(ps, dis);
	return (0);
}

int	main(int argc, char **argv)
{
	t_ps	ps;
	int		first;

	if (argc < 2)
		return (0);
	ft_bzero(&ps, sizeof(t_ps));
	ps.strat = STRATEGY_ADAPTIVE;
	first = parse_flags(argc, argv, &ps);
	if (first < 0)
	{
		write(2, "Error\n", 6);
		return (1);
	}
	if (first >= argc)
		return (0);
	if (!process_argv(argc - first + 1, argv + first - 1, &ps.a))
		return (1);
	push_swap(&ps);
	free_stack(&ps.a);
	free_stack(&ps.b);
	return (0);
}
