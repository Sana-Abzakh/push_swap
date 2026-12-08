
#include "push_swap.h"

/*Tasnim V*/
void	print_stack(t_stack *stack)
{
	while (stack)
	{
		ft_printf("%d", stack->value);
		if (stack->next)
			ft_printf(" -> ");
		stack = stack->next;
	}
	ft_printf("\n");
}

int	main(int ac, char **av)
{
	int		strat;
	int		s_idx;
    int		bench;
	t_stack	*a;

	if (ac < 2)
		return (0);
	a = NULL;
	strat = STRATEGY_ADAPTIVE;
	bench = 0;
	s_idx = parse_strat(ac, av, &strat, &bench);
	if (s_idx == -1)
		return (write(2, "Error\n", 6), 1);
	if (!process_argv(ac, av, s_idx, &a))
	{
		free_stack(&a);
		return (1);
	}
	push_swap(&a, strat, bench);
	free_stack(&a);
	return (0);
}


int	push_swap(t_stack **a, int strat, int bench)
{
	t_stack	*b;
	double	dis;
	int		selected;

	b = NULL;
	if (!a || !*a)
		return (0);
	dis = disorder(*a);
	if (is_sorted(*a))
	{
		if (bench)
			print_bench(strat, dis);
		return (0);
	}
	selected = select_strategy(strat, dis);
	if (selected == STRATEGY_SIMPLE)
		sort_simple(a, &b);
	else if (selected == STRATEGY_MEDIUM)
		sort_medium(a, &b);
	else if (selected == STRATEGY_COMPLEX)
		sort_complex(a, &b);
	if (bench)
		print_bench(selected, dis);
	free_stack(&b);
	return (0);
}
/*END Tasnim V*/
// new main

// static void	init_ps(t_ps *ps)
// {
// 	ft_bzero(ps, sizeof(t_ps));
// 	ps->strat = STRATEGY_ADAPTIVE;
// }

// static void	free_ps(t_ps *ps)
// {
// 	free_stack(&ps->a);
// 	free_stack(&ps->b);
// }

// /*
// ** Adaptive: pick strategy from disorder.
// **   0.00 .. 0.19 -> simple
// **   0.20 .. 0.49 -> medium
// **   0.50 .. 1.00 -> complex
// */
// static int	adaptive_pick(double dis)
// {
// 	if (dis < 0.2)
// 		return (STRATEGY_SIMPLE);
// 	if (dis < 0.5)
// 		return (STRATEGY_MEDIUM);
// 	return (STRATEGY_COMPLEX);
// }

// static void	dispatch_sort(t_ps *ps, double dis)
// {
// 	int	strat;

// 	strat = ps->strat;
// 	if (strat == STRATEGY_ADAPTIVE)
// 		strat = adaptive_pick(dis);
// 	if (strat == STRATEGY_SIMPLE)
// 		sort_simple(&ps->a, &ps->b);
// 	else if (strat == STRATEGY_COMPLEX)
// 		sort_simple(&ps->a, &ps->b);
// 	//to be changed later to sort_meduim and sort_complex
// 	else
// 		sort_simple(&ps->a, &ps->b);
// }

// static void	do_sort(t_ps *ps, double dis)
// {
// 	int	size;

// 	size = stack_size(ps->a);
// 	if (!is_sorted(ps->a))
// 	{
// 		if (size == 2)
// 			sort_two(&ps->a);
// 		else if (size == 3)
// 			sort_three(&ps->a);
// 		else
// 			dispatch_sort(ps, dis);
// 	}
// 	if (ps->bench)
// 		print_bench(ps, dis);
// }

// int	main(int argc, char **argv)
// {
// 	t_ps	ps;
// 	int		first;

// 	if (argc < 2)
// 		return (0);
// 	init_ps(&ps);
// 	first = parse_flags(argc, argv, &ps);
// 	if (first < 0)
// 	{
// 		ft_putstr_fd("Error\n", 2);
// 		return (1);
// 	}
// 	if (first >= argc)
// 		return (0);
// 	/* process_argv expects argv[0] to be a dummy; pass shifted args */
// 	if (!process_argv(argc - first + 1, argv + first - 1, &ps.a))
// 	{
// 		free_ps(&ps);
// 		return (1);
// 	}
// 	do_sort(&ps, disorder(ps.a));
// 	free_ps(&ps);
// 	return (0);
// }

// #include "push_swap.h"

// void	print_stack(t_stack *stack)
// {
// 	while (stack)
// 	{
// 		ft_printf("%d", stack->value);
// 		if (stack->next)
// 			ft_printf(" -> ");
// 		stack = stack->next;
// 	}
// 	ft_printf("\n");
// }

// int	main(int ac, char **av)
// {
// 	int		strat;
// 	int		s_idx;
// 	t_stack	*a;

// 	if (ac < 2)
// 		return (0);
// 	s_idx = parse_strat(ac, av, &strat);
// 	if (s_idx == -1)
// 	{
// 		ft_putstr_fd("Error\n", 2);
// 		return (1);
// 	}
// 	a = NULL;
// 	if (!process_argv(ac - s_idx + 1, av + s_idx - 1, &a))
// 		return (1);
// 	printf("Stack A parsed successfully:\n");
// 	print_stack(a);
// 	if (strat == 1)
// 		printf("simple strat\n");
// 	else if (strat == 2)
// 		printf("medium strat\n");
// 	else if (strat == 3)
// 		printf("complex strat\n");
// 	else
// 		printf("adaptive strat\n");
// 	free_stack(&a);
// 	return (0);
// }

// // int push_swap(int ac, char **av, t_stack **a)
// // {
// //     //process strat selection
// //     // process input
// //     // calculate disorder
// //     // choose strategy
// //     // printf operations
// // }