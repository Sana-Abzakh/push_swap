/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   simple.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: sabzakh <sabzakh@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/02 14:18:44 by sabzakh           #+#    #+#             */
/*   Updated: 2026/12/02 14:18:48 by sabzakh          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

/#include "push_swap.h"
#include <stdio.h>

void	ft_selection_sort(int arr[], int n)
{
	int	i;
	int	min;
	int	j;
	int	tmp;

	i = 0;
	while (i < (n - 1))
	{
		min = i;
		j = i + 1;
		while (j < n)
		{
			if (arr[j] < arr[min])
				min = j;
			j++;
		}
		if (min != i)
		{
			tmp = arr[i];
			arr[i] = arr[min];
			arr[min] = tmp;
		}
		i++;
	}
}

void	printarray(int arr[], int n)
{
	int	i;

	i = 0;
	while (i < n)
	{
		printf("%d ", arr[i]);
		i++;
	}
	printf("\n");
}
int	main(void)
{
	int n;

	int arr[] = {64, 25, 12, 22, 11};
	n = sizeof(arr) / sizeof(arr[0]);
	printf("original array: ");
	printarray(arr, n);

	ft_selection_sort(arr, n);
	printf("sorted array: \n");
	printarray(arr, n);
}