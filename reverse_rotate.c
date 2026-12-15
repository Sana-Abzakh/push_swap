/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   reverse_rotate.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: taabdelh <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/15 16:11:37 by taabdelh          #+#    #+#             */
/*   Updated: 2026/12/15 16:12:16 by taabdelh         ###   ########.fr       */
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

static void	rev_rotate_one(t_stack **stack)
{
	t_stack	*temp;

	if (!stack || !*stack || !(*stack)->next)
		return ;
	temp = stack_last(*stack);
	stack_before_last(*stack)->next = NULL;
	temp->next = *stack;
	*stack = temp;
}

void	do_rra(t_ps *ps)
{
	rev_rotate_one(&ps->a);
	ft_putstr_fd("rra\n", 1);
	ps->ops.rra++;
	ps->ops.total++;
}

void	do_rrb(t_ps *ps)
{
	rev_rotate_one(&ps->b);
	ft_putstr_fd("rrb\n", 1);
	ps->ops.rrb++;
	ps->ops.total++;
}

void	do_rrr(t_ps *ps)
{
	rev_rotate_one(&ps->a);
	rev_rotate_one(&ps->b);
	ft_putstr_fd("rrr\n", 1);
	ps->ops.rrr++;
	ps->ops.total++;
}
