/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   complex.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: sabzakh <marvin@42.fr>                     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/26 17:36:02 by sabzakh           #+#    #+#             */
/*   Updated: 2026/12/26 17:36:03 by sabzakh          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

static void	quick_b(t_ps *ps, int lo, int size);

static void	split_a(t_ps *ps, int pivot, int move, int stay)
{
	int	rotated;

	rotated = 0;
	while (move > 0)
	{
		if (ps->a->index < pivot)
		{
			do_pb(ps);
			move--;
		}
		else
		{
			do_ra(ps);
			rotated++;
		}
	}
	if (stack_size(ps->a) > stay)
		while (rotated--)
			do_rra(ps);
}

static void	split_b(t_ps *ps, int pivot, int move, int stay)
{
	int	rotated;

	rotated = 0;
	while (move > 0)
	{
		if (ps->b->index >= pivot)
		{
			do_pa(ps);
			move--;
		}
		else
		{
			do_rb(ps);
			rotated++;
		}
	}
	if (stack_size(ps->b) > stay)
		while (rotated--)
			do_rrb(ps);
}

static void	quick_a(t_ps *ps, int lo, int size)
{
	int	half;

	if (size == 2 && ps->a->index > ps->a->next->index)
		do_sa(ps);
	if (size <= 2)
		return ;
	half = size / 2;
	split_a(ps, lo + half, half, size - half);
	quick_a(ps, lo + half, size - half);
	quick_b(ps, lo, half);
}

static void	quick_b(t_ps *ps, int lo, int size)
{
	int	half;

	if (size == 2 && ps->b->index < ps->b->next->index)
		do_sb(ps);
	if (size <= 2)
	{
		while (size--)
			do_pa(ps);
		return ;
	}
	half = size / 2;
	split_b(ps, lo + half, size - half, half);
	quick_a(ps, lo + half, size - half);
	quick_b(ps, lo, half);
}

void	sort_complex(t_ps *ps)
{
	if (!ps || !ps->a || is_sorted(ps->a))
		return ;
	assign_index(ps->a);
	quick_a(ps, 0, stack_size(ps->a));
}
