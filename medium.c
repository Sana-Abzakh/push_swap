#include "push_swap.h"

void    assign_sort_index(t_stack **stack_a)
{
    t_stack *current;
    t_stack *runner;
    int rank;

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
/*
void    Chunk_Sorting(t_stack **stack_a, t_stack **stack_b)
{
    int size;
    int chunk_size;
    int start;
    int end;
    int count;
    int target;
    int rotation;

    size = stack_size(*stack_a);
    chunk_size = 1;
    while (chunk_size * chunk_size <= size)
        chunk_size++;
    chunk_size--;
    start = 0;
    end = chunk_size - 1;
    count = 0;
    rotation = 0;
    target = end - start + 1;
    while (count < target)
    {
        while (*stack_a)
        {
            if((*stack_a)->index >= start && (*stack_a)->index <= end)
            {
                pb(stack_a, stack_b);
                count++;
            }
            else
                ra(stack_a);
    }

}*/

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