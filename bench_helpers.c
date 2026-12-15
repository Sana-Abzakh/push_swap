/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   bench_helpers.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: sabzakh <sabzakh@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/15 16:42:09 by sabzakh           #+#    #+#             */
/*   Updated: 2026/12/15 16:42:10 by sabzakh          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

static void	print_op_line1(t_ops *ops, int fd)
{
	ft_putstr_fd("[bench] sa: ", fd);
	ft_putnbr_fd(ops->sa, fd);
	ft_putstr_fd(" sb: ", fd);
	ft_putnbr_fd(ops->sb, fd);
	ft_putstr_fd(" ss: ", fd);
	ft_putnbr_fd(ops->ss, fd);
	ft_putstr_fd(" pa: ", fd);
	ft_putnbr_fd(ops->pa, fd);
	ft_putstr_fd(" pb: ", fd);
	ft_putnbr_fd(ops->pb, fd);
	ft_putchar_fd('\n', fd);
}

static void	print_op_line2(t_ops *ops, int fd)
{
	ft_putstr_fd("[bench] ra: ", fd);
	ft_putnbr_fd(ops->ra, fd);
	ft_putstr_fd(" rb: ", fd);
	ft_putnbr_fd(ops->rb, fd);
	ft_putstr_fd(" rr: ", fd);
	ft_putnbr_fd(ops->rr, fd);
	ft_putstr_fd(" rra: ", fd);
	ft_putnbr_fd(ops->rra, fd);
	ft_putstr_fd(" rrb: ", fd);
	ft_putnbr_fd(ops->rrb, fd);
	ft_putstr_fd(" rrr: ", fd);
	ft_putnbr_fd(ops->rrr, fd);
	ft_putchar_fd('\n', fd);
}

void	print_ops(t_ops *ops, int fd)
{
	print_op_line1(ops, fd);
	print_op_line2(ops, fd);
}
