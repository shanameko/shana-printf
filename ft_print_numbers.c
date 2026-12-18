/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_print_numbers.c                                 :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: obenboua <obenboua@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/17 02:08:20 by obenboua          #+#    #+#             */
/*   Updated: 2026/12/18 22:51:00 by obenboua         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "ft_printf.h"

int	ft_diptr(int n)
{
	int		count;
	long	nb;
	char	res;

	nb = n;
	count = 0;
	if (nb < 0)
	{
		count += write(1, "-", 1);
		nb *= -1;
	}
	if (nb >= 10)
		count += ft_diptr(nb / 10);
	res = (nb % 10) + '0';
	count += write(1, &res, 1);
	return (count);
}

int	ft_upr(unsigned int n)
{
	char	c;
	int		count;

	count = 0;
	if (n >= 10)
		count += ft_upr(n / 10);
	c = (n % 10) + '0';
	count += write(1, &c, 1);
	return (count);
}

int	ft_xxpr(uintptr_t n, const char *base)
{
	int	count;

	count = 0;
	if (n >= 16)
		count += ft_xxpr(n / 16, base);
	count += write(1, &base[n % 16], 1);
	return (count);
}
