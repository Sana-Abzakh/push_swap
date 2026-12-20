/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   mhelpers.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: taabdelh <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/15 16:02:31 by taabdelh          #+#    #+#             */
/*   Updated: 2026/12/20 21:27:02 by taabdelh         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

static int	get_max_index(t_stack *stack)
{
	t_stack	*current;
	int		max;

	if (!stack)
		return (-1);
	current = stack;
	max = current->index;
	while (current)
	{
		if (current->index > max)
			max = current->index;
		current = current->next;
	}
	return (max);
}

static int	get_index_position(t_stack *stack, int index)
{
	t_stack	*current;
	int		position;

	if (!stack)
		return (-1);
	current = stack;
	position = 0;
	while (current)
	{
		if (current->index == index)
			return (position);
		current = current->next;
		position++;
	}
	return (-1);
}

static void	move_max_to_top(t_ps *ps, int position, int size)
{
	int	i;

	i = 0;
	if (position <= size / 2)
	{
		while (i < position)
		{
			do_rb(ps);
			i++;
		}
	}
	else
	{
		while (i < size - position)
		{
			do_rrb(ps);
			i++;
		}
	}
}

void	push_back_to_a(t_ps *ps)
{
	int	max;
	int	position;
	int	size;

	if (!ps || !ps->b)
		return ;
	while (ps->b)
	{
		size = stack_size(ps->b);
		max = get_max_index(ps->b);
		position = get_index_position(ps->b, max);
		move_max_to_top(ps, position, size);
		do_pa(ps);
	}
}
