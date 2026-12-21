/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   simple.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: sabzakh <sabzakh@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/02 14:18:44 by sabzakh           #+#    #+#             */
/*   Updated: 2026/12/21 12:52:10 by sabzakh          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

static void	sort_small(t_ps *ps)
{
	int	size;

	while (ps->a)
	{
		size = stack_size(ps->a);
		bring_to_top(ps, get_index(ps->a, get_min(ps->a)), size);
		do_pb(ps);
	}
	while (ps->b)
		do_pa(ps);
}

void	sort_simple(t_ps *ps)
{
	int	size;

	if (stack_size(ps->a) <= 5)
	{
		sort_small(ps);
		return ;
	}
	while (ps->a)
	{
		size = stack_size(ps->a);
		bring_to_top(ps, get_index(ps->a, get_min(ps->a)), size);
		do_ra(ps);
		do_rra(ps);
		do_pb(ps);
	}
	while (ps->b)
		do_pa(ps);
}
