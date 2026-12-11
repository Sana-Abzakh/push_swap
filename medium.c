/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   medium.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: taabdelh <taabdelh@student.42amman.com>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/11 20:21:49 by taabdelh          #+#    #+#             */
/*   Updated: 2026/12/11 20:21:49 by taabdelh         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

void	assign_sort_index(t_stack **stack_a)
{
	t_stack	*current;
	t_stack	*runner;
	int		rank;

	if (!stack_a || !*stack_a)
		return ;
	current = *stack_a;
	while (current)
	{
		rank = 0;
		runner = *stack_a;
		while (runner != NULL)
		{
			if (runner->value < current->value)
				rank++;
			runner = runner->next;
		}
		current->index = rank;
		current = current->next;
	}
}

int	get_chunk_size(int size)
{
	int	chunk_size;

	if (size <= 0)
		return (0);
	chunk_size = 1;
	while (chunk_size <= size / chunk_size)
		chunk_size++;
	chunk_size--;
	return (chunk_size);
}

void	process_nchunk(t_stack **stack_a, t_stack **stack_b, int start, int end)
{
	int	mid;

	mid = (start + end) / 2;
	pb(stack_a, stack_b);
	if (*stack_b && (*stack_b)->index <= mid)
		rb(stack_b);
}

void	push_chunk(t_stack **stack_a, t_stack **stack_b, int start, int end)
{
	int	count;
	int	target;
	int	size;
	int	i;

	if (!stack_a || !stack_b || !*stack_a)
		return ;
	target = (end - start) + 1;
	count = 0;
	size = stack_size(*stack_a);
	i = 0;
	while (*stack_a && count < target && i < size)
	{
		if ((*stack_a)->index >= start && (*stack_a)->index <= end)
		{
			process_nchunk(stack_a, stack_b, start, end);
			count++;
		}
		else
			ra(stack_a);
		i++;
	}
}

void	push_all_chunks(t_stack **stack_a, t_stack **stack_b)
{
	int	size;
	int	chunk_size;
	int	start;
	int	end;

	if (!stack_a || !stack_b || !*stack_a)
		return ;
	size = stack_size(*stack_a);
	chunk_size = get_chunk_size(size);
	start = 0;
	end = chunk_size - 1;
	while (start < size)
	{
		if (end >= size)
			end = size - 1;
		push_chunk(stack_a, stack_b, start, end);
		start += chunk_size;
		end += chunk_size;
	}
}

int	get_max_index(t_stack *stack)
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

int	get_index_position(t_stack *stack, int index)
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

void	move_max_to_top(t_stack **stack_b, int position, int size)
{
	int	i;

	i = 0;
	if (position <= size / 2)
	{
		while (i < position)
		{
			rb(stack_b);
			i++;
		}
	}
	else
	{
		while (i < size - position)
		{
			rrb(stack_b);
			i++;
		}
	}
}


void	push_back_to_a(t_stack **stack_a, t_stack **stack_b)
{
	int	max;
	int	position;
	int	size;

	if (!stack_a || !stack_b || !*stack_b)
		return ;
	while (*stack_b)
	{
		size = stack_size(*stack_b);
		max = get_max_index(*stack_b);
		position = get_index_position(*stack_b, max);
		move_max_to_top(stack_b, position, size);
		pa(stack_b, stack_a);
	}
}

void	sort_medium(t_stack **stack_a, t_stack **stack_b)
{
	if (!stack_a || !*stack_a || !stack_b)
		return ;
	assign_sort_index(stack_a);
	push_all_chunks(stack_a, stack_b);
	push_back_to_a(stack_a, stack_b);
}

void	print_stack(t_stack *stack)
{
	t_stack	*current;

	current = stack;
	while (current != NULL)
	{
		ft_printf("%i\n", current->value);
		current = current->next;
	}
	ft_printf("\n\n");
}

int	main(void)
{
	t_stack	*a;
	t_stack	*b;

	a = node_new(2);
	a->next = node_new(1);
	a->next->next = node_new(3);
	a->next->next->next = node_new(5);
	a->next->next->next->next = node_new(4);
	b = NULL;
	ft_printf("Before sorting:\n");
	print_stack(a);
	sort_medium(&a, &b);
	ft_printf("\nAfter sorting:\n");
	print_stack(a);
	print_stack(b);
	free_stack(&a);
	free_stack(&b);
	return (0);
}
/*
void	print_stack(t_stack *stack)
{
	while (stack)
	{
		ft_printf("%d -> %d\n", stack->value, stack->index);
		stack = stack->next;
	}
}

int main()
{
    t_stack	*a = node_new(20);
	a->next = node_new(10);
	a->next->next = node_new(-1);

    assign_index(&a);
    print_stack(a);
	return (0);
}
*/
