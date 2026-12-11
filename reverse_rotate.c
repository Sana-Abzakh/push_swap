/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   reverse_rotate.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+        
	+:+     */
/*   By: taabdelh <marvin@42.fr>                    +#+  +:+      
	+#+        */
/*                                                +#+#+#+#+#+  
	+#+           */
/*   Created: 2026/12/02 12:32:19 by taabdelh          #+#    #+#             */
/*   Updated: 2026/12/02 12:35:24 by taabdelh         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"


t_stack	*stack_before_last(t_stack *stack)
{
	if (!stack || !stack->next)
		return (NULL);
	while (stack->next && stack->next->next)
		stack = stack->next;
	return (stack);
}

void	rra(t_stack **stack_a)
{
	t_stack *temp;

	if (!stack_a || !*stack_a || !(*stack_a)->next)
		return ;
	temp = stack_last(*stack_a);
	stack_before_last(*stack_a)->next = NULL;
	temp->next = *stack_a;
	*stack_a = temp;
}

void	do_rra(t_ps *ps)
{
	rra(&ps->a);
	ft_putstr_fd("rra\n", 1);
	ps->ops.rra++;
	ps->ops.total++;
}

void	rrb(t_stack **stack_b)
{
	t_stack *temp;

	if (!stack_b || !*stack_b || !(*stack_b)->next)
		return ;
	temp = stack_last(*stack_b);
	stack_before_last(*stack_b)->next = NULL;
	temp->next = *stack_b;
	*stack_b = temp;
}

void	do_rrb(t_ps *ps)
{
	rrb(&ps->b);
	ft_putstr_fd("rrb\n", 1);
	ps->ops.rrb++;
	ps->ops.total++;
}

void	rrr(t_stack **stack_a, t_stack **stack_b)
{
	rra(stack_a);
	rrb(stack_b);
}

void	do_rrr(t_ps *ps)
{
	rrr(&ps->a, &ps->b);
	ft_putstr_fd("rrr\n", 1);
	ps->ops.rrr++;
	ps->ops.total++;
}

/*
void	print_stack(t_stack *stack)
{
    t_stack *current;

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
    t_stack	*a = node_new(1);
	a->next = node_new(2);
	a->next->next = node_new(3);

	t_stack	*b = node_new(10);
	b->next = node_new(20);
	b->next->next = node_new(30);

    rra(&a);
    print_stack(a);

    rrb(&b);
    print_stack(b);

    rrr(&a, &b);
    print_stack(a);
    print_stack(b);
    return (0);
}*/
