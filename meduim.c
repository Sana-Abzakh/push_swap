/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   meduim.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: taabdelh <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/15 16:02:19 by taabdelh          #+#    #+#             */
/*   Updated: 2026/12/20 21:26:53 by taabdelh         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

static int	get_chunk_size(int size)
{
	int	chunk_size;

	if (size <= 0)
		return (0);
	chunk_size = 1;
	while (chunk_size <= size / chunk_size)
		chunk_size++;
	chunk_size--;
	return ((chunk_size * 5) / 2);
}

static void	process_nchunk(t_ps *ps, int start, int end)
{
	int	mid;

	mid = (start + end) / 2;
	do_pb(ps);
	if (ps->b && ps->b->index < mid)
		do_rb (ps);
}

static void	push_chunk(t_ps *ps, int start, int end)
{
	int	count;
	int	target;
	int	size;
	int	i;

	if (!ps || !ps->a)
		return ;
	target = (end - start) + 1;
	count = 0;
	size = stack_size(ps->a);
	i = 0;
	while (ps->a && count < target && i < size)
	{
		if (ps->a->index >= start && ps->a->index <= end)
		{
			process_nchunk(ps, start, end);
			count++;
		}
		else
			do_ra(ps);
		i++;
	}
}

static void	push_all_chunks(t_ps *ps)
{
	int	size;
	int	chunk_size;
	int	start;
	int	end;

	if (!ps || !ps->a)
		return ;
	size = stack_size(ps->a);
	chunk_size = get_chunk_size(size);
	start = 0;
	end = chunk_size - 1;
	while (start < size)
	{
		if (end >= size)
			end = size - 1;
		push_chunk(ps, start, end);
		start += chunk_size;
		end += chunk_size;
	}
}

void	sort_medium(t_ps *ps)
{
	if (!ps || !ps->a)
		return ;
	assign_index(ps->a);
	push_all_chunks(ps);
	push_back_to_a(ps);
}
