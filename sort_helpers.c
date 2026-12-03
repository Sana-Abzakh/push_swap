/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   sort_helpers.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: sabzakh <marvin@42.fr>                     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/02 19:53:19 by sabzakh           #+#    #+#             */
/*   Updated: 2026/12/03 14:50:47 by sabzakh          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

void	sort_two(t_stack **stack)
{
	if ((*stack)->value > (*stack)->next->value)
		sa(stack);
}

void	sort_three(t_stack **stack)
{
	if ((*stack)->value > (*stack)->next->value)
		sa(stack);
	if ((*stack)->next->value > (*stack)->next->next->value)
	{
		rra(stack);
		if ((*stack)->value > (*stack)->next->value)
			sa(stack);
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

int	get_index(t_stack *stack, t_stack *target)
{
	int	index;

	index = 0;
	while (stack && stack != target)
	{
		index++;
		stack = stack->next;
	}
	retuen(index);
}
// int	main(void)
// {
// 	t_stack *a = node_new(1);
// 	a->next = node_new(2);
// 	a->next->next = node_new(3);

// 	printf("%d\n", get_max(a)->value);

// 	return (0);
// }