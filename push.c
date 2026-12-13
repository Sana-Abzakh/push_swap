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


static void	push_top(t_stack **src, t_stack **dst)
{
	t_stack *temp;

	if (!src || !dst || !*src)
		return ;
	temp = *src;
	*src = temp->next;
	temp->next = *dst;
	*dst = temp;
}

/* Writes and counts the push operations */
void	do_pa(t_ps *ps)
{
	push_top(&ps->b, &ps->a);
	ft_putstr_fd("pa\n", 1);
	ps->ops.pa++;
	ps->ops.total++;
}

void	do_pb(t_ps *ps)
{
	push_top(&ps->a, &ps->b);
	ft_putstr_fd("pb\n", 1);
	ps->ops.pb++;
	ps->ops.total++;
}