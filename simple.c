/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   simple.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: sabzakh <marvin@42.fr>                     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/02 14:18:44 by sabzakh           #+#    #+#             */
/*   Updated: 2026/12/03 15:32:13 by sabzakh          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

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

void	bring_to_top(t_stack **stack, int i, int size)
{
	if (i <= size / 2)
	{
		while (i > 0)
		{
			ra(stack);
			i--;
		}
	}
	else
	{
		while (i < size)
		{
			rra(stack);
			i++;
		}
	}
}

void	sort_simple(t_stack **stack_a, t_stack **stack_b)
{
	int		size;
	int		index;
	t_stack	*min;

	if (!stack_a || !*stack_a || !stack_b)
		return ;
	while (*stack_a)
	{
		size = stack_size(*stack_a);
		min = get_min(*stack_a);
		index = get_index(*stack_a, min);
		bring_to_top(stack_a, index, size);
		pb(stack_a, stack_b);
	}
	while (*stack_b)
		pa(stack_b, stack_a);
}

// void	print_stack(t_stack *stack)
// {
// 	t_stack	*current;

// 	current = stack;
// 	while (current != NULL)
// 	{
// 		ft_printf("%i\n", current->value);
// 		current = current->next;
// 	}
// 	ft_printf("\n\n");
// }

// int	main(void)
// {
// 	t_stack	*a;
// 	t_stack	*b;

// 	a = node_new(2);
// 	a->next = node_new(1);
// 	a->next->next = node_new(3);
// 	a->next->next->next = node_new(5);
// 	a->next->next->next->next = node_new(4);
// 	b = NULL;
// 	print_stack(a);
// 	print_stack(b);
// 	sort_simple(&a, &b);
// 	print_stack(a);
// 	print_stack(b);
// 	return (0);
// }
