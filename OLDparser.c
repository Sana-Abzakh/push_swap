/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parser.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: sabzakh <sabzakh@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/02 14:19:28 by sabzakh           #+#    #+#             */
/*   Updated: 2026/12/02 14:19:30 by sabzakh          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

int	parse_flags(int argc, char **argv, t_ps *ps)
{
	int flag;
	
	flag = 0;
	if (ft_strcmp(arg, "--bench") == 0)
	{
		if (*bench)
			return (-1);
		*bench = 1;
	}
	else if (ft_strcmp(arg, "--adaptive") == 0)
		flag = STRATEGY_ADAPTIVE;
	else if (ft_strcmp(arg, "--simple") == 0)
		flag = STRATEGY_SIMPLE;
	else if (ft_strcmp(arg, "--medium") == 0)
		flag = STRATEGY_MEDIUM;
	else if (ft_strcmp(arg, "--complex") == 0)
		flag = STRATEGY_COMPLEX;
	else if (arg[0] == '-' && arg[1] == '-')
		return (-1);
	else
		return (0);
	if (flag && *strat)
		return (-1);
	if (flag)
		*strat = flag;
	return (1);
}

int	parse_strat(int ac, char **av, int *strat ,int *bench)
{
	int	i;
	int	result;

	if (!av || !strat || !bench)
		return (-1);
	*strat = 0;
	*bench = 0;
	i = 1;
	while (i < ac && av[i])
	{
		result = get_strat(av[i], strat, bench);
		if (result == -1)
			return (-1);
		if (result == 0)
			break ;
		i++;
	}
	if (*strat == 0)
		*strat = STRATEGY_ADAPTIVE;
	if (i >= ac)
		return (-1);
	return (i);
}

static int	sign_check(const char *s, int *i)
{
	int	sign;

	sign = 1;
	if (s[*i] == '-' || s[*i] == '+')
	{
		if (s[*i] == '-')
			sign = -1;
		(*i)++;
	}
	return (sign);
}

int	parse_int(const char *s, int *out)
{
	int		i;
	long	n;
	int		sign;

	i = 0;
	n = 0;
	sign = sign_check(s, &i);
	if (!s[i])
		return (0);
	while (s[i])
	{
		if (!ft_isdigit(s[i]))
			return (0);
		n = n * 10 + (s[i] - '0');
		if ((sign == 1 && n > INT_MAX) || (sign == -1 && -n < INT_MIN))
			return (0);
		i++;
	}
	*out = (int)(sign * n);
	return (1);
}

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