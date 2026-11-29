#include "push_swap.h"

void    ft_pb(t_stack **stack_a, t_stack **stack_b)
{
    t_stack *temp;

    if(!stack_a || !stack_b || !*stack_a)
        return ;
    temp = *stack_a;
    *stack_a = temp->next;
    temp->next =*stack_b;
    *stack_b = temp;
}