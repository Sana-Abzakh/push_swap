/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   simple.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: sabzakh <marvin@42.fr>                     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/02 14:18:44 by sabzakh           #+#    #+#             */
/*   Updated: 2026/12/02 21:56:57 by sabzakh          ###   ########.fr       */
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

void	bring_to_top(t_stack *stack, int i, int size)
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

void	sort_simple(t_stack **stack)
{
	int	size;

	size = stack_size(*stack);
}

// this is the selection sort but for arrays

void	ft_selection_sort(int arr[], int n)
{
	int	i;
	int	min;
	int	j;
	int	tmp;

	i = 0;
	while (i < (n - 1))
	{
		min = i;
		j = i + 1;
		while (j < n)
		{
			if (arr[j] < arr[min])
				min = j;
			j++;
		}
		if (min != i)
		{
			tmp = arr[i];
			arr[i] = arr[min];
			arr[min] = tmp;
		}
		i++;
	}
}

// int	main(void)
// {
// 	t_stack *a;

// 	a = node_new(3);
// 	a->next = node_new(1);
// 	a->next->next = node_new(2);
// 	printf("before:\n");
// 	print_stack(a);
// 	sort_three(&a);
// 	printf("after:\n");
// 	print_stack(a);
// 	return (0);
// }