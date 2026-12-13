/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   rotate.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+        
	+:+     */
/*   By: sabzakh <marvin@42.fr>                     +#+  +:+      
	+#+        */
/*                                                +#+#+#+#+#+  
	+#+           */
/*   Created: 2026/12/13 15:27:11 by sabzakh           #+#    #+#             */
/*   Updated: 2026/12/13 15:27:11 by sabzakh          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"


static void	rotate_one(t_stack **stack)
{
	t_stack *temp;

	if (!stack || !*stack || !(*stack)->next)
		return ;
	temp = *stack;
	*stack = temp->next;
	temp->next = NULL;
	stack_last(*stack)->next = temp;
}

void	do_ra(t_ps *ps)
{
	rotate_one(&ps->a);
	ft_putstr_fd("ra\n", 1);
	ps->ops.ra++;
	ps->ops.total++;
}

void	do_rb(t_ps *ps)
{
	rotate_one(&ps->b);
	ft_putstr_fd("rb\n", 1);
	ps->ops.rb++;
	ps->ops.total++;
}

void	do_rr(t_ps *ps)
{
	rotate_one(&ps->a);
	rotate_one(&ps->b);
	ft_putstr_fd("rr\n", 1);
	ps->ops.rr++;
	ps->ops.total++;
}
