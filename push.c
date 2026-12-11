/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   push.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+        
	+:+     */
/*   By: taabdelh <marvin@42.fr>                    +#+  +:+      
	+#+        */
/*                                                +#+#+#+#+#+  
	+#+           */
/*   Created: 2026/12/02 12:20:51 by taabdelh          #+#    #+#             */
/*   Updated: 2026/12/02 12:26:16 by taabdelh         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"


void	pa(t_stack **stack_b, t_stack **stack_a)
{
	t_stack *temp;

	if (!stack_b || !stack_a || !*stack_b)
		return ;
	temp = *stack_b;
	*stack_b = temp->next;
	temp->next = *stack_a;
	*stack_a = temp;
}

void	do_pa(t_ps *ps)
{
	pa(&ps->b, &ps->a);
	ft_putstr_fd("pa\n", 1);
	ps->ops.pa++;
	ps->ops.total++;
}
/*this function is to write and count the operations*/
void	pb(t_stack **stack_a, t_stack **stack_b)
{
	t_stack *temp;

	if (!stack_a || !stack_b || !*stack_a)
		return ;
	temp = *stack_a;
	*stack_a = temp->next;
	temp->next = *stack_b;
	*stack_b = temp;
}

void	do_pb(t_ps *ps)
{
	pb(&ps->a, &ps->b);
	ft_putstr_fd("pb\n", 1);
	ps->ops.pb++;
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
    t_stack	*a = node_new(2);
	a->next = node_new(1);
	a->next->next = node_new(3);

	t_stack	*b = node_new(20);
	b->next = node_new(10);
	b->next->next = node_new(30);

    pa(&b, &a);
    print_stack(b);
    print_stack(a);

    pb(&a, &b);
    print_stack(a);
    print_stack(b);
    

    return (0);
}*/
