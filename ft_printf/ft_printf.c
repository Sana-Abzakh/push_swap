/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_printf.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: taabdelh <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/10/27 12:47:08 by taabdelh          #+#    #+#             */
/*   Updated: 2026/11/03 11:53:48 by taabdelh         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "ft_printf.h"

int	ft_conversion(char type, va_list *args)
{
	if (type == 'c')
		return (ft_putchar(va_arg(*args, int)));
	else if (type == 's')
		return (ft_putstr(va_arg(*args, char *)));
	else if (type == 'p')
		return (ft_putptr(va_arg(*args, void *)));
	else if (type == 'd' || type == 'i')
		return (ft_putnbr(va_arg(*args, int)));
	else if (type == 'u')
		return (ft_put_unsigned(va_arg(*args, unsigned int)));
	else if (type == 'x')
		return (ft_puthex(va_arg(*args, unsigned int),
				"0123456789abcdef"));
	else if (type == 'X')
		return (ft_puthex(va_arg(*args, unsigned int),
				"0123456789ABCDEF"));
	else if (type == '%')
		return (ft_putchar('%'));
	return (0);
}

int	ft_printf(const char *formats, ...)
{
	va_list	args;
	int		i;
	int		count;

	va_start(args, formats);
	i = 0;
	count = 0;
	if (!formats)
		return (-1);
	while (formats[i] != '\0')
	{
		if (formats[i] == '%' && formats[i + 1] != '\0')
		{
			count += ft_conversion(formats[i + 1], &args);
			i += 2;
		}
		else
		{
			count += write(1, &formats[i], 1);
			i++;
		}
	}
	va_end(args);
	return (count);
}
/*
int main()
{
	int c = 0;

    ft_printf("Hello World\n");
    ft_printf("Character: %c\n", 'A');
    ft_printf("String: %s\n", "42 Amman");
	ft_printf("Pointer: %p \n", &c);
    ft_printf("Pointer: %p %p\n", NULL, 0);
    ft_printf("Integer: %d\n", -2147483648);
    ft_printf("Integer: %d\n", INT_MAX);
    ft_printf("Integer: %d\n", INT_MIN);
    ft_printf("Unsigned: %u\n", 4294967295u);
    ft_printf("Hex: %x\n", 255);
    ft_printf("HEX: %X\n", 255);
    ft_printf("Percent: %%\n");
    printf("Hello World\n");
    printf("Character: %c\n", 'A');
    printf("String: %s\n", "42 Amman");
	printf("Pointer: %p \n", &c);
    printf("Pointer: %p %p\n", NULL, (void *) 0);
    printf("Integer: %ld\n", -2147483648);
    printf("Integer: %d\n", INT_MAX);
    printf("Integer: %d\n", INT_MIN);
    printf("Unsigned: %u\n", 4294967295u);
    printf("Hex: %x\n", 255);
    printf("HEX: %X\n", 255);
    printf("Percent: %%\n");
}
*/