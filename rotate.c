/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   rotate.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: taabdelh <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/02 12:30:18 by taabdelh          #+#    #+#             */
/*   Updated: 2026/12/02 12:31:58 by taabdelh         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

void	ra(t_stack **stack_a)
{
	t_stack	*temp;

	if (!stack_a || !*stack_a || !(*stack_a)->next)
		return ;
	temp = *stack_a;
	*stack_a = temp->next;
	temp->next = NULL;
	stack_last(*stack_a)->next = temp;
}

void	rb(t_stack **stack_b)
{
	t_stack	*temp;

	if (!stack_b || !*stack_b || !(*stack_b)->next)
		return ;
	temp = *stack_b;
	*stack_b = temp->next;
	temp->next = NULL;
	stack_last(*stack_b)->next = temp;
}

void	rr(t_stack **stack_a, t_stack **stack_b)
{
	ra(stack_a);
	rb(stack_b);
}

/*
void    print_stack(t_stack *stack)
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

int main()
{
    t_stack	*a = node_new(1);
	a->next = node_new(2);
	a->next->next = node_new(3);

	t_stack	*b = node_new(10);
	b->next = node_new(20);
	b->next->next = node_new(30);

    ra(&a);
    print_stack(a);

    rb(&b);
    print_stack(b);

    rr(&a, &b);
    print_stack(a);
    print_stack(b);
    return (0);
}*/
