#include "push_swap.h"

void    ft_sb(t_stack **stack_b)
{
    t_stack *temp;
    t_stack *first;
    t_stack *second;

    if(!stack_b || !*stack_b || !(*stack_b)->next)
        return;
    first = *stack_b;
    temp = first->next;
    second = temp->next;
    first->next = second;
    *stack_b = temp;
    temp->next = first;
}