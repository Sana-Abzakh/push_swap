/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_puthex_ptr_unsig.c                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: taabdelh <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/03 10:05:58 by taabdelh          #+#    #+#             */
/*   Updated: 2026/11/03 10:21:15 by taabdelh         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "ft_printf.h"

int	ft_puthex(unsigned long n, char *base)
{
	int	count;

	count = 0;
	if (n >= 16)
		count += ft_puthex(n / 16, base);
	count += write(1, &base[n % 16], 1);
	return (count);
}

int	ft_putptr(void *ptr)
{
	unsigned long	n;
	int				count;

	if (!ptr)
		return (write(1, "(nil)", 5));
	n = (unsigned long)ptr;
	count = write(1, "0x", 2);
	count += ft_puthex(n, "0123456789abcdef");
	return (count);
}

int	ft_put_unsigned(unsigned int n)
{
	int		count;
	char	c;

	count = 0;
	if (n > 9)
		count += ft_put_unsigned(n / 10);
	c = (n % 10) + '0';
	count += write(1, &c, 1);
	return (count);
}
