
#include "ft_printf.h"

int	ft_putchar(int c)
{
	char	chr;

	chr = (char)c;
	return (write(1, &chr, 1));
}

int	ft_putnbr(int n)
{
	int		count;
	char	c;

	count = 0;
	if (n == -2147483648)
		return (write(1, "-2147483648", 11));
	if (n < 0)
	{
		count += write(1, "-", 1);
		n = -n;
	}
	if (n > 9)
		count += ft_putnbr(n / 10);
	c = (n % 10) + '0';
	count += write(1, &c, 1);
	return (count);
}

int	ft_putstr(char *s)
{
	int	count;

	count = 0;
	if (!s)
		return (write(1, "(null)", 6));
	while (s[count])
		count += write(1, &s[count], 1);
	return (count);
}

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
