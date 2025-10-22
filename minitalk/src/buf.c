/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   buf.c                                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: bkralova <bkralova@student.42prague.com    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/19 21:16:04 by bkralova          #+#    #+#             */
/*   Updated: 2025/08/25 21:19:28 by bkralova         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minitalk.h"

static int	grow(t_buf *b, size_t need)
{
	size_t	new_cap;
	char	*new_data;
	size_t	i;

	if (b->cap)
		new_cap = b->cap;
	else
		new_cap = 64;
	while (new_cap < b->len + need)
		new_cap *= 2;
	new_data = (char *)malloc(new_cap);
	if (!new_data)
		return (0);
	i = 0;
	while (i < b->len)
	{
		new_data[i] = b->data[i];
		i++;
	}
	free(b->data);
	b->data = new_data;
	b->cap = new_cap;
	return (1);
}

int	buf_init(t_buf *b)
{
	b->data = NULL;
	b->len = 0;
	b->cap = 0;
	return (1);
}

int	buf_push_char(t_buf *b, char c)
{
	if (b->len + 1 > b->cap)
	{
		if (!grow(b, 1))
			return (0);
	}
	b->data[b->len++] = c;
	return (1);
}

void	buf_reset(t_buf *b)
{
	b->len = 0;
}

void	buf_free(t_buf *b)
{
	free(b->data);
	b->data = NULL;
	b->len = 0;
	b->cap = 0;
}
