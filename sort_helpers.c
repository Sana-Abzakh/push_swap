/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   sort_helpers.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: sabzakh <marvin@42.fr>                     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/02 19:53:19 by sabzakh           #+#    #+#             */
/*   Updated: 2026/12/08 22:16:00 by sabzakh          ###   ########.fr       */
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

t_stack	*get_min(t_stack *stack)
{
	t_stack	*current;
	t_stack	*min;

	min = stack;
	current = stack->next;
	while (current)
	{
		if (current->value < min->value)
			min = current;
		current = current->next;
	}
	return (min);
}

t_stack	*get_max(t_stack *stack)
{
	t_stack	*current;
	t_stack	*max;

	max = stack;
	current = stack->next;
	while (current)
	{
		if (current->value > max->value)
			max = current;
		current = current->next;
	}
	return (max);
}

// int	main(void)
// {
// 	t_stack *a = node_new(1);
// 	a->next = node_new(2);
// 	a->next->next = node_new(3);

// 	printf("%d\n", get_max(a)->value);

// 	return (0);
// }