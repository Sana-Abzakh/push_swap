/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   disorder.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: sabzakh <sabzakh@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/02 14:20:06 by sabzakh           #+#    #+#             */
/*   Updated: 2026/12/02 14:20:07 by sabzakh          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */


#include "push_swap.h"

double	disorder(t_stack *a)
{
	t_stack *node;
	size_t mis;
	size_t pairs;
	size_t ssize;

	ssize = stack_size(a);
	if (ssize < 2)
		return (0.0);
	mis = 0;
	pairs = ssize * (ssize - 1) / 2;
	while (a != NULL)
	{
		node = a->next;
		while (node != NULL)
		{
			if (a->value > node->value)
				mis++;
			node = node->next;
		}
		a = a->next;
	}
	return ((double)mis / (double)pairs);
}