/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   bench.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: sabzakh <sabzakh@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/02 14:18:29 by sabzakh           #+#    #+#             */
/*   Updated: 2026/12/02 14:18:34 by sabzakh          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

// print disorder

static void	print_disorder(double disorder, int fd)
{
	int	n;
	int	dec;
	int i;

	i = ((int)(disorder * 10000 + 0.5));
	n = i / 100;
	dec  = i % 100;
	ft_putstr_fd("[bench] disorder: ", fd);
	ft_putnbr_fd(n, fd);
	ft_putchar_fd('.', fd);
	if (dec < 10)
		ft_putchar_fd('0', fd);
	ft_putnbr_fd(dec, fd);
	ft_putendl_fd("%", fd);
}
// print strat
static void	print_strategy_name(int strategy, int fd)
{
	if (strategy == STRATEGY_SIMPLE)
		ft_putstr_fd("Simple / O(n²)", fd);
	//simple is to be changed once we decide the algorithm
	else if (strategy == STRATEGY_MEDIUM)
		ft_putstr_fd("Medium / O(n√n)", fd);
	//medium is to be changed once we decide the algorithm
	else if (strategy == STRATEGY_COMPLEX)
		ft_putstr_fd("Complex / O(nlog n)", fd);
	//complex is to be changed once we decide the algorithm
	else
		ft_putstr_fd("Adaptive", fd);
}

// print operations

//
//
//

// print bench

void	print_bench(t_ps *ps, double disorder)
{
	print_disorder(disorder, 2);
	ft_putstr_fd("[bench] strategy: ", 2);
	print_strategy_name(ps->strat, 2);
	ft_putchar_fd('\n', 2);
	ft_putstr_fd("[bench] total_ops: ", 2);
	//ft_putnbr_fd()
	ft_putchar_fd('\n', 2);
	//operation lines here
}

int	main(void)
{
	print_disorder(0.5754, 2);
	print_strategy_name(0, 2);
	ft_putchar_fd('\n', 2);

	print_disorder(0.4905, 2);
	print_strategy_name(1, 2);
	ft_putchar_fd('\n', 2);

	print_disorder(0.29, 2);
	print_strategy_name(2, 2);
	ft_putchar_fd('\n', 2);

	print_disorder(0.9999, 2);
	print_strategy_name(3, 2);
	ft_putchar_fd('\n', 2);
}