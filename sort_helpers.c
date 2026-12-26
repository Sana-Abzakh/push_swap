/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   sort_helpers.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: sabzakh <marvin@42.fr>                     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/02 19:53:19 by sabzakh           #+#    #+#             */
/*   Updated: 2026/12/26 17:39:10 by sabzakh          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

void	sort_two(t_ps *ps)
{
	if (ps->a->value > ps->a->next->value)
		do_sa(ps);
}

void	sort_three(t_ps *ps)
{
	if (ps->a->value > ps->a->next->value)
		do_sa(ps);
	if (ps->a->next->value > ps->a->next->next->value)
	{
		do_rra(ps);
		if (ps->a->value > ps->a->next->value)
			do_sa(ps);
	}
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

void	assign_index(t_stack *stack)
{
	int		rank;
	t_stack	*curr;
	t_stack	*other;

	curr = stack;
	while (curr)
	{
		rank = 0;
		other = stack;
		while (other)
		{
			if (other->value < curr->value)
				rank++;
			other = other->next;
		}
		curr->index = rank;
		curr = curr->next;
	}
}
