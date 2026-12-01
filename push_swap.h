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

typedef struct s_stack
{
	int				value;
	int				index;
	struct s_stack	*next;
}					t_stack;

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

#endif
