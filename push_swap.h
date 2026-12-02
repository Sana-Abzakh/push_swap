/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   push_swap.h                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: sabzakh <sabzakh@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/02 14:19:37 by sabzakh           #+#    #+#             */
/*   Updated: 2026/12/02 16:49:49 by sabzakh          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */


#ifndef PUSH_SWAP_H
# define PUSH_SWAP_H

# include "libft/libft.h"
# include "ft_printf/ft_printf.h"
# include <fcntl.h>
# include <limits.h>
# include <stddef.h>
# include <stdio.h>
# include <stdlib.h>
# include <unistd.h>

# define STRATEGY_ADAPTIVE 0
# define STRATEGY_SIMPLE 1
# define STRATEGY_MEDIUM 2
# define STRATEGY_COMPLEX 3

typedef struct s_stack
{
	int				value;
	int				index;
	struct s_stack	*next;
}					t_stack;

typedef struct s_ps
{
	int				strat;
	int				bench;
}					t_ps;

double				disorder(t_stack *a);
int					parse_int(const char *s, int *out);
int					process_argv(int argc, char **argv, t_stack **a);
t_stack				*node_new(int value);
void				stack_add_back(t_stack **stack, t_stack *new);
void				free_stack(t_stack **stack);
int					has_duplicate(t_stack *a, int value);
int					stack_size(t_stack *stack);
int					has_duplicate(t_stack *a, int value);
int					parse_strat(int ac, char **av, int *strat);
t_stack				*stack_last(t_stack *stack);
/*op*/
void   sa(t_stack **stack_a);
void    sb(t_stack **stack_b);
void    ss(t_stack **stack_a, t_stack **stack_b);
void    pa(t_stack **stack_b, t_stack **stack_a);
void    pb(t_stack **stack_a, t_stack **stack_b);
void    ra(t_stack **stack_a);
void    rb(t_stack **stack_b);
void    rr(t_stack **stack_a, t_stack **stack_b);
t_stack	*stack_before_last(t_stack *stack);
void    rra(t_stack **stack_a);
void    rrb(t_stack **stack_b);
void    rrr(t_stack **stack_a, t_stack **stack_b);

void	sort_two(t_stack **stack_a);
void    print_stack(t_stack *stack);

#endif
