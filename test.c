#include "push_swap.h"
#include <stdio.h>

// static void	print_stack(t_stack *stack)
// {
// 	while (stack)
// 	{
// 		printf("%d", stack->value);
// 		if (stack->next)
// 			printf(" -> ");
// 		stack = stack->next;
// 	}
// 	printf("\n");
// }

// int	main(int argc, char **argv)
// {
// 	t_stack	*a;

// 	a = NULL;
// 	if (!process_argv(argc, argv, &a))
// 	{
// 		printf("No arguments provided (argc < 2).\n");
// 		return (0);
// 	}
// 	printf("Stack A parsed successfully:\n");
// 	print_stack(a);
// 	free_stack(&a);
// 	return (0);
// }

// static int	is_duplicate(char **argv)
// {
// 	int	i;
// 	int	j;

// 	i = 1;
// 	while (argv[i])
// 	{
// 		j = i + 1;
// 		while (argv[j])
// 		{
// 			if (ft_strcmp(argv[i], argv[j]) == 0)
// 				return (1);
// 			j++;
// 		}
// 		i++;
// 	}
// 	return (0);
// }

// int is_correct(char **argv)
// {
// 	int i;

// 	i = 1;
// 	while(argv[i])
// 	{
// 		if(!parse_int(argv[i]))
// 			return(0);
// 		i++;
// 	}
// 	if(is_duplicate(argv))
// 		return(0);
// 	return(1);
// }

// int	main(int argc, char **argv)
// {
// 	if (argc < 2)
// 		printf("no command line was passed\n");
// 	if (is_duplicate(argv))
// 		printf("duplicate found\n");
// 	else
// 		printf("no duplicates\n");
// 	return (0);
// }

// int	main(int argc, char **argv)
// {
// 	int i;
// 	int value;

// 	i = 1;
// 	if (argc < 2)
// 		printf("no command line was passed\n");
// 	while (i < argc)
// 	{
// 		if (parse_int(argv[i], &value))
// 			printf("Parsed integer: %d\n", value);
// 		else
// 			printf("Invalid integer: %s\n", argv[i]);
// 		i++;
// 	}
// }