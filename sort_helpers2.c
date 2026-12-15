/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   sort_helpers2.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: sabzakh <sabzakh@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/15 16:42:49 by sabzakh           #+#    #+#             */
/*   Updated: 2026/12/15 16:42:50 by sabzakh          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

void	bring_to_top(t_ps *ps, int i, int size)
{
	if (i <= size / 2)
	{
		while (i > 0)
		{
			do_ra(ps);
			i--;
		}
	}
	else
	{
		while (i < size)
		{
			do_rra(ps);
			i++;
		}
	}
}

int	get_index(t_stack *stack, t_stack *target)
{
	int	index;

	index = 0;
	while (stack && stack != target)
	{
		index++;
		stack = stack->next;
	}
	return (index);
}

int	is_sorted(t_stack *stack)
{
	while (stack && stack->next)
	{
		if (stack->value > stack->next->value)
			return (0);
		stack = stack->next;
	}
	return (1);
}
