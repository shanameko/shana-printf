/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_printf.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: obenboua <obenboua@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/17 02:08:20 by obenboua          #+#    #+#             */
/*   Updated: 2026/12/17 02:08:23 by obenboua         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "ft_printf.h"

static int	ft_putunsigned(unsigned int n)
{
	char	c;
	int		count;

	count = 0;
	if (n >= 10)
		count += ft_putunsigned(n / 10);
	c = (n % 10) + '0';
	count += write(1, &c, 1);
	return (count);
}

static int	ft_puthex(uintptr_t n, const char *base)
{
	char	c;
	int		count;

	count = 0;
	if (n >= 16)
		count += ft_puthex(n / 16, base);
	c = base[n % 16];
	count += write(1, &c, 1);
	return (count);
}

static int	ft_printnumber(int n)
{
	int	count;

	if (n < 0)
	{
		count = write(1, "-", 1);
		return (count + ft_putunsigned(0u - (unsigned int)n));
	}
	return (ft_putunsigned((unsigned int)n));
}

static int	ft_convert_extra(char specifier, va_list *args)
{
	char	*str;
	void	*ptr;
	size_t	len;
	int		count;

	if (specifier == 'd' || specifier == 'i')
		return (ft_printnumber(va_arg(*args, int)));
	if (specifier == 's')
	{
		str = va_arg(*args, char *);
		if (!str)
			return (write(1, "(null)", 6));
		len = 0;
		while (str[len])
			len++;
		return (write(1, str, len));
	}
	if (specifier != 'p')
		return (0);
	ptr = va_arg(*args, void *);
	if (!ptr)
		return (write(1, "(nil)", 5));
	count = write(1, "0x", 2);
	return (count + ft_puthex((uintptr_t)ptr, "0123456789abcdef"));
}

int	ft_convert(char specifier, va_list *args)
{
	char	c;

	if (specifier == 'c')
	{
		c = va_arg(*args, int);
		return (write(1, &c, 1));
	}
	else if (specifier == '%')
		return (write(1, "%", 1));
	else if (specifier == 'x')
		return (ft_puthex(va_arg(*args, unsigned int),
				"0123456789abcdef"));
	else if (specifier == 'X')
		return (ft_puthex(va_arg(*args, unsigned int),
				"0123456789ABCDEF"));
	else if (specifier == 'u')
		return (ft_putunsigned(va_arg(*args, unsigned int)));
	return (ft_convert_extra(specifier, args));
}
