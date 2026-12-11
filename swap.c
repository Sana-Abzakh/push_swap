/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   swap.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+        
	+:+     */
/*   By: taabdelh <marvin@42.fr>                    +#+  +:+      
	+#+        */
/*                                                +#+#+#+#+#+  
	+#+           */
/*   Created: 2026/12/02 12:26:53 by taabdelh          #+#    #+#             */
/*   Updated: 2026/12/02 12:29:54 by taabdelh         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"


void	sa(t_stack **stack_a)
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

void	do_sa(t_ps *ps)
{
	sa(&ps->a);
	ft_putstr_fd("sa\n", 1);
	ps->ops.sa++;
	ps->ops.total++;
}

void	sb(t_stack **stack_b)
{
	t_stack *temp;
	t_stack *first;
	t_stack *second;

	if (!stack_b || !*stack_b || !(*stack_b)->next)
		return ;
	first = *stack_b;
	temp = first->next;
	second = temp->next;
	first->next = second;
	*stack_b = temp;
	temp->next = first;
}

void	do_sb(t_ps *ps)
{
	sb(&ps->b);
	ft_putstr_fd("sb\n", 1);
	ps->ops.sb++;
	ps->ops.total++;
}

void	ss(t_stack **stack_a, t_stack **stack_b)
{
	sa(stack_a);
	sb(stack_b);
}

void	do_ss(t_ps *ps)
{
	ss(&ps->a, &ps->b);
	ft_putstr_fd("ss\n", 1);
	ps->ops.ss++;
	ps->ops.total++;
}
// void    print_stack(t_stack *stack)
// {
//     t_stack *current;

//     current = stack;
//     while (current != NULL)
//     {
//         ft_printf("%i\n", current->value);
//         current = current->next;
//     }
//     ft_printf("\n\n");
// }

// int main()
// {
// t_stack	*a = node_new(2);
// a->next = node_new(1);
//
//
// t_stack	*b = node_new(20);
// b->next = node_new(10);
// b->next->next = node_new(30);
//
// sa(&a);
// print_stack(a);
//
// sb(&b);
// print_stack(b);
//
// ss(&a, &b);
// print_stack(a);
// print_stack(b);
// return (0);
// }
//