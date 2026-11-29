#include "push_swap.h"

void    ft_pa(t_stack **stack_b, t_stack **stack_a)
{
    t_stack *temp;

    if(!stack_b || !stack_a || !*stack_b)
        return ;
    temp = *stack_b;
    *stack_b = temp->next;
    temp->next =*stack_a;
    *stack_a = temp;
}