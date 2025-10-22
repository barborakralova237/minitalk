/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   utils.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: bkralova <bkralova@student.42prague.com    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/19 21:16:18 by bkralova          #+#    #+#             */
/*   Updated: 2025/08/25 19:18:06 by bkralova         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minitalk.h"

static int	is_space(int c)
{
	return (c == ' ' || (c >= '\t' && c <= '\r'));
}

int	mt_atoi(const char *s)
{
	long	res;
	int		neg;

	res = 0;
	neg = 1;
	while (*s && is_space(*s))
		s++;
	if (*s == '+' || *s == '-')
	{
		if (*s == '-')
			neg = -1;
		s++;
	}
	while (*s >= '0' && *s <= '9')
	{
		res = res * 10 + (*s - '0');
		s++;
	}
	return ((int)(res * neg));
}

static void	putchar_fd(char c, int fd)
{
	write(fd, &c, 1);
}

void	mt_putnbr(int n)
{
	long	nb;
	char	d;

	nb = n;
	if (nb < 0)
	{
		putchar_fd('-', 1);
		nb = -nb;
	}
	if (nb >= 10)
		mt_putnbr((int)(nb / 10));
	d = (char)('0' + (nb % 10));
	putchar_fd(d, 1);
}

void	mt_putstr(const char *s)
{
	size_t	i;

	if (!s)
		return ;
	i = 0;
	while (s[i])
		i++;
	write(1, s, i);
}
