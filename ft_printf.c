/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_printf.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: obenboua <obenboua@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/17 02:08:20 by obenboua          #+#    #+#             */
/*   Updated: 2026/12/18 22:51:00 by obenboua         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "ft_printf.h"

static int	ft_format(char spec, va_list args)
{
	int		rval;
	char	c;

	rval = 0;
	if (spec == '%')
		rval += write(1, "%", 1);
	else if (spec == 'c')
	{
		c = va_arg(args, int);
		rval += write(1, &c, 1);
	}
	else if (spec == 's')
		rval += ft_strpr(va_arg(args, char *));
	else if (spec == 'd' || spec == 'i')
		rval += ft_diptr(va_arg(args, int));
	else if (spec == 'u')
		rval += ft_upr(va_arg(args, unsigned int));
	else if (spec == 'x')
		rval += ft_xxpr(va_arg(args, unsigned int), "0123456789abcdef");
	else if (spec == 'X')
		rval += ft_xxpr(va_arg(args, unsigned int), "0123456789ABCDEF");
	else if (spec == 'p')
		rval += ft_pptr(va_arg(args, void *));
	return (rval);
}

int	ft_printf(const char *format, ...)
{
	va_list	args;
	int		i;
	int		rval;

	i = 0;
	rval = 0;
	va_start(args, format);
	while (format[i])
	{
		if (format[i] == '%')
		{
			i++;
			if (!format[i])
				break ;
			rval += ft_format(format[i], args);
		}
		else
			rval += write(1, &format[i], 1);
		i++;
	}
	va_end(args);
	return (rval);
}
