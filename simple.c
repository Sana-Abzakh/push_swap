/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   simple.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: sabzakh <sabzakh@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/02 14:18:44 by sabzakh           #+#    #+#             */
/*   Updated: 2026/12/20 16:10:31 by sabzakh          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

void	sort_simple(t_ps *ps)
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
