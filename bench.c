/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   bench.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: sabzakh <marvin@42.fr>                     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/02 14:18:29 by sabzakh           #+#    #+#             */
/*   Updated: 2026/12/09 15:42:59 by sabzakh          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

static void	print_disorder(double disorder, int fd)
{
	int	n;
	int	dec;
	int	i;

	i = ((int)(disorder * 10000 + 0.5));
	n = i / 100;
	dec = i % 100;
	ft_putstr_fd("[bench] disorder: ", fd);
	ft_putnbr_fd(n, fd);
	ft_putchar_fd('.', fd);
	if (dec < 10)
		ft_putchar_fd('0', fd);
	ft_putnbr_fd(dec, fd);
	ft_putendl_fd("%", fd);
}

static void	print_complexity(int strategy, int fd)
{
	if (strategy == STRATEGY_SIMPLE)
		ft_putstr_fd("O(n²)", fd);
	else if (strategy == STRATEGY_MEDIUM)
		ft_putstr_fd("O(n√n)", fd);
	else
		ft_putstr_fd("O(n log n)", fd);
}

static void	print_strategy_name(t_ps *ps, int fd)
{
	if (ps->strat == STRATEGY_SIMPLE)
		ft_putstr_fd("Simple / ", fd);
	else if (ps->strat == STRATEGY_MEDIUM)
		ft_putstr_fd("Medium / ", fd);
	else if (ps->strat == STRATEGY_COMPLEX)
		ft_putstr_fd("Complex / ", fd);
	else
		ft_putstr_fd("Adaptive / ", fd);
	print_complexity(ps->picked, fd);
}

void	print_bench(t_ps *ps, double disorder)
{
	print_disorder(disorder, 2);
	ft_putstr_fd("[bench] strategy: ", 2);
	print_strategy_name(ps, 2);
	ft_putchar_fd('\n', 2);
	ft_putstr_fd("[bench] total_ops: ", 2);
	ft_putnbr_fd(ps->ops.total, 2);
	ft_putchar_fd('\n', 2);
	print_ops(&ps->ops, 2);
}
