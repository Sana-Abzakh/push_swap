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


static void	swap_top_two(t_stack **stack)
{
	t_stack *first;
	t_stack *second;

	if (!stack || !*stack || !(*stack)->next)
		return ;
	first = *stack;
	second = first->next;
	first->next = second->next;
	second->next = first;
	*stack = second;
}

void	do_sa(t_ps *ps)
{
	swap_top_two(&ps->a);
	ft_putstr_fd("sa\n", 1);
	ps->ops.sa++;
	ps->ops.total++;
}

void	do_sb(t_ps *ps)
{
	swap_top_two(&ps->b);
	ft_putstr_fd("sb\n", 1);
	ps->ops.sb++;
	ps->ops.total++;
}

void	do_ss(t_ps *ps)
{
	swap_top_two(&ps->a);
	swap_top_two(&ps->b);
	ft_putstr_fd("ss\n", 1);
	ps->ops.ss++;
	ps->ops.total++;
}