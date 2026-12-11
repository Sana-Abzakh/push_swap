/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   push_swap.h                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: sabzakh <marvin@42.fr>                     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/11 20:17:37 by sabzakh           #+#    #+#             */
/*   Updated: 2026/12/11 23:15:58 by sabzakh          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef PUSH_SWAP_H
# define PUSH_SWAP_H

# include "ft_printf/ft_printf.h"
# include "libft/libft.h"
# include <fcntl.h>
# include <limits.h>
# include <stddef.h>
# include <stdio.h>
# include <stdlib.h>
# include <unistd.h>

# define STRATEGY_NONE -1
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

typedef struct s_ops
{
	int				sa;
	int				sb;
	int				ss;
	int				pa;
	int				pb;
	int				ra;
	int				rb;
	int				rr;
	int				rra;
	int				rrb;
	int				rrr;
	int				total;
}					t_ops;

typedef struct s_ps
{
	t_stack			*a;
	t_stack			*b;
	t_ops			ops;
	int				strat;
	int				bench;
	int				size;
	int				picked;
}					t_ps;

double				disorder(t_stack *a);
int					parse_int(const char *s, int *out);
int					process_argv(int argc, char **argv, t_stack **a);
t_stack				*node_new(int value);
void				stack_add_back(t_stack **stack, t_stack *new);
void				free_stack(t_stack **stack);
int					has_duplicate(t_stack *a, int value);
int					stack_size(t_stack *stack);
int					parse_flags(int argc, char **argv, t_ps *ps);
t_stack				*stack_last(t_stack *stack);
/*op*/
void				sa(t_stack **stack_a);
void				sb(t_stack **stack_b);
void				ss(t_stack **stack_a, t_stack **stack_b);
void				pa(t_stack **stack_b, t_stack **stack_a);
void				pb(t_stack **stack_a, t_stack **stack_b);
void				ra(t_stack **stack_a);
void				rb(t_stack **stack_b);
void				rr(t_stack **stack_a, t_stack **stack_b);
t_stack				*stack_before_last(t_stack *stack);
void				rra(t_stack **stack_a);
void				rrb(t_stack **stack_b);
void				rrr(t_stack **stack_a, t_stack **stack_b);
void				do_pa(t_ps *ps);
void				do_pb(t_ps *ps);
void				do_ra(t_ps *ps);
void				do_rb(t_ps *ps);
void				do_rr(t_ps *ps);
void				do_rra(t_ps *ps);
void				do_rrb(t_ps *ps);
void				do_rrr(t_ps *ps);
void				do_sa(t_ps *ps);
void				do_sb(t_ps *ps);
void				do_ss(t_ps *ps);

void				sort_two(t_ps *ps);
void				sort_three(t_ps *ps);
void				print_stack(t_stack *stack);
int					get_index(t_stack *stack, t_stack *target);
t_stack				*get_min(t_stack *stack);
t_stack				*get_max(t_stack *stack);
void				bring_to_top(t_ps *ps, int i, int size);
void				sort_simple(t_ps *ps);
void				print_bench(t_ps *ps, double disorder);
void				print_ops(t_ops *ops, int fd);
int					is_sorted(t_stack *stack);

void				sort_complex(t_ps *ps);

#endif
/*medium*/
void				assign_sort_index(t_stack **stack_a);
int					get_chunk_size(int size);
void				process_nchunk(t_stack **stack_a, t_stack **stack_b,
						int start, int end);
void				push_chunk(t_stack **stack_a, t_stack **stack_b, int start,
						int end);
void				push_all_chunks(t_stack **stack_a, t_stack **stack_b);
int					get_max_index(t_stack *stack);
int					get_index_position(t_stack *stack, int index);
void				move_max_to_top(t_stack **stack_b, int position, int size);
void				push_back_to_a(t_stack **stack_a, t_stack **stack_b);
void				sort_medium(t_stack **stack_a, t_stack **stack_b);
void				sort_complex(t_ps *ps);

#endif
