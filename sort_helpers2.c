#include "push_swap.h"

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

int	is_sorted(t_stack *stack)
{
	while (stack && stack->next)
	{
		if (stack->value > stack->next->value)
			return (0);
		stack = stack->next;
	}
	return (1);
}