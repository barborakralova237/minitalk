/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   utils2.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: bkralova <bkralova@student.42prague.c      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/25 19:16:43 by bkralova          #+#    #+#             */
/*   Updated: 2025/08/25 19:21:25 by bkralova         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minitalk.h"

void	mt_putendl(const char *s)
{
	size_t	i;

	if (s)
	{
		i = 0;
		while (s[i])
			i++;
		write(1, s, i);
	}
	write(1, "\n", 1);
}

void	mt_error(const char *msg, int exit_code)
{
	size_t	i;

	if (msg)
	{
		i = 0;
		while (msg[i])
			i++;
		write(2, msg, i);
	}
	write(2, "\n", 1);
	exit(exit_code);
}
