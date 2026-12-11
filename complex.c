/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   complex.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: sabzakh <marvin@42.fr>                     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/11 19:55:44 by sabzakh           #+#    #+#             */
/*   Updated: 2026/12/11 20:13:25 by sabzakh          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

static int	get_max_bits(int size)
{
	int	bits;

	bits = 0;
	while ((size - 1) >> bits)
		bits++;
	return (bits);
}

void	assign_index(t_stack *stack)
{
	t_stack	*curr;
	t_stack	*other;
	int		rank;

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

void	sort_complex(t_ps *ps)
{
	int	bit;
	int	max_bits;
	int	size;
	int	i;

	if (!ps || !ps->a)
		return ;
	assign_index(ps->a);
	size = stack_size(ps->a);
	max_bits = get_max_bits(size);
	bit = -1;
	while (++bit < max_bits)
	{
		i = -1;
		while (++i < size)
		{
			if ((ps->a->index >> bit) & 1)
				do_ra(ps);
			else
				do_pb(ps);
		}
		while (ps->b)
			do_pa(ps);
	}
}
