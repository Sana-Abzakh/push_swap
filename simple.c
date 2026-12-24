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

static int	find_min_pos(t_stack *a)
{
	t_stack	*cur;
	int		min_index;
	int		min_pos;
	int		pos;

	cur = a;
	min_index = cur->index;
	min_pos = 0;
	pos = 0;
	while (cur)
	{
		if (cur->index < min_index)
		{
			min_index = cur->index;
			min_pos = pos;
		}
		cur = cur->next;
		pos++;
	}
	return (min_pos);
}

void	bring_to_top(t_ps *ps, int pos)
{
	int	size;

	size = stack_size(ps->a);
	if (pos <= size / 2)
	{
		while (pos-- > 0)
			do_ra(ps);
	}
	else
	{
		while (pos++ < size)
			do_rra(ps);
	}
}

void	sort_simple_select(t_ps *ps)
{
	int	min_pos;

	while (stack_size(ps->a) > 3)
	{
		min_pos = find_min_pos(ps->a);
		bring_to_top(ps, min_pos);
		do_pb(ps);
	}
	sort_three(ps);
	while (ps->b)
		do_pa(ps);
}

void	sort_simple(t_ps *ps)
{
	if (!ps || !ps->a || stack_size(ps->a) <= 1)
		return ;
	assign_index(ps->a);
	sort_simple_select(ps);
}
