/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parser.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: sabzakh <marvin@42.fr>                     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/02 14:19:28 by sabzakh           #+#    #+#             */
/*   Updated: 2026/12/04 20:19:30 by sabzakh          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

// static int	get_strat(char *s)
// {
// 	if (ft_strcmp(s, "--adaptive") == 0)
// 		return (STRATEGY_ADAPTIVE);
// 	else if (ft_strcmp(s, "--simple") == 0)
// 		return (STRATEGY_SIMPLE);
// 	else if (ft_strcmp(s, "--medium") == 0)
// 		return (STRATEGY_MEDIUM);
// 	else if (ft_strcmp(s, "--complex") == 0)
// 		return (STRATEGY_COMPLEX);
// 	else if (ft_strcmp(s, "--bench") == 0)
// 		return (0);
// 	else
// 		return (0);
// 	return (1);
// }

int	parse_flags(int argc, char **argv, t_ps *ps)
{
	int	i;

	i = 1;
	while (i < argc && argv[i][0] == '-')
	{
		if (ft_strcmp(argv[i], "--bench") == 0)
			ps->bench = 1;
		else if (ft_strcmp(argv[i], "--adaptive") == 0)
			ps->strat = STRATEGY_ADAPTIVE;
		else if (ft_strcmp(argv[i], "--simple") == 0)
			ps->strat = STRATEGY_SIMPLE;
		else if (ft_strcmp(argv[i], "--medium") == 0)
			ps->strat = STRATEGY_MEDIUM;
		else if (ft_strcmp(argv[i], "--complex") == 0)
			ps->strat = STRATEGY_COMPLEX;
		else
			return (-1);
		i++;
	}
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