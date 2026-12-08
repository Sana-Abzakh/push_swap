/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parse_argv.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: sabzakh <sabzakh@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/02 14:19:11 by sabzakh           #+#    #+#             */
/*   Updated: 2026/12/02 15:45:03 by sabzakh          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

static void	free_split(char **split)
{
	int	i;

	if (!split)
		return ;
	i = 0;
	while (split[i])
	{
		free(split[i]);
		i++;
	}
	free (split);
}

static void	exit_error(char **split, t_stack **a)
{
	if (split)
		free_split(split);
	if (a && *a)
		free_stack(a);
	ft_putstr_fd("Error\n", 2);
	exit(1);
}

int	has_duplicate(t_stack *a, int value)
{
	while (a)
	{
		if (a->value == value)
			return (1);
		a = a->next;
	}
	return (0);
}

int	process_argv(int argc, char **argv, int start, t_stack **a)
{
	int		i;
	int		j;
	int		value;
	char	**split;
	t_stack	*new_node;

	if (argc < 2)
		return (0);
	i = start;
	while (i < argc)
	{
		split = ft_split(argv[i], ' ');
		if (!split || !split[0])
			exit_error(split, a);
		j = 0;
		while (split[j])
		{
			if (!parse_int(split[j], &value) || has_duplicate(*a, value))
				exit_error(split, a);
			new_node = node_new(value);
			if (!new_node)
				exit_error(split, a);
			stack_add_back(a, new_node);
			j++;
		}
		free_split(split);
		i++;
	}
	return (1);
}