#include "push_swap.h"

static void	print_stack(t_stack *stack)
{
	while (stack)
	{
		printf("%d", stack->value);
		if (stack->next)
			printf(" -> ");
		stack = stack->next;
	}
	printf("\n");
}

int	main(int ac, char **av)
{
	int		strat;
	int		s_idx;
	t_stack	*a;

	if (ac < 2)
		return (0);
	s_idx = parse_strat(ac, av, &strat);
	if (s_idx == -1)
	{
		ft_putstr_fd("Error\n", 2);
		return (1);
	}
	a = NULL;
	if (!process_argv(ac - s_idx + 1, av + s_idx - 1, &a))
		return (1);
	printf("Stack A parsed successfully:\n");
	print_stack(a);
	if (strat == 2)
		printf("simple strat\n");
	else if (strat == 3)
		printf("medium strat\n");
	else if (strat == 4)
		printf("complex strat\n");
	else
		printf("adaptive strat\n");
	free_stack(&a);
	return (0);
}

// int push_swap(int ac, char **av, t_stack **a)
// {
//     //process strat selection
//     // process input
//     // calculate disorder
//     // choose strategy
//     // printf operations
// }