/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   simple.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: sabzakh <sabzakh@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/02 14:18:44 by sabzakh           #+#    #+#             */
/*   Updated: 2026/12/02 16:49:06 by sabzakh          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"


t_stack *get_min(t_stack *stack)
{
	t_stack *current;
	t_stack *min;

	min = stack;
	current = stack->next;

	while (current)
	{
		if (current->value < min->value)
			min = current;
		current = current->next;
	}
	return(min);
}

void	sort_two(t_stack **stack_a)
{
	if (!stack_a || !*stack_a || !(*stack_a)->next)
		return ;
	if ((*stack_a)->value > (*stack_a)->next->value)
		sa(stack_a);
}

int	main(void)
{
	t_stack	*a;

	a = node_new(2);
	a->next = node_new(1);
	printf("before:\n");
	print_stack(a);
	sort_two(&a);
	printf("after:\n");
	print_stack(a);
	return (0);
}

// void simple(t_stack *a)
// {
// 	int size;

// 	size = stack_size(*a);
// 	if (size == 2)
// 		sort_two(*a);
// 	else if (size == 3)
// 		sort_three (*a);
// 	else 
// 		sort_simple(*a);
// }





// void	ft_selection_sort(int arr[], int n)
// {
	// int	i;
	// int	min;
	// int	j;
	// int	tmp;
// 
	// i = 0;
	// while (i < (n - 1))
	// {
		// min = i;
		// j = i + 1;
		// while (j < n)
		// {
			// if (arr[j] < arr[min])
				// min = j;
			// j++;
		// }
		// if (min != i)
		// {
			// tmp = arr[i];
			// arr[i] = arr[min];
			// arr[min] = tmp;
		// }
		// i++;
	// }
// }
// 
// 
// 
// 
// void	printarray(int arr[], int n)
// {
	// int	i;
// 
	// i = 0;
	// while (i < n)
	// {
		// printf("%d ", arr[i]);
		// i++;
	// }
	// printf("\n");
// }
// int	main(void)
// {
	// int n;
// 
	// int arr[] = {64, 25, 12, 22, 11};
	// n = sizeof(arr) / sizeof(arr[0]);
	// printf("original array: ");
	// printarray(arr, n);
// 
	// ft_selection_sort(arr, n);
	// printf("sorted array: \n");
	// printarray(arr, n);
// }