#include "push_swap.h"

void   ft_sa(t_stack **stack_a)
{
    t_stack *temp;
    t_stack *first;
    t_stack *second;

    if (!stack_a || !*stack_a || !(*stack_a)->next)
        return ;
    first = *stack_a;
    temp = first->next;
    second = temp->next;
    first->next = second;
    *stack_a = temp;
    temp->next = first;
}