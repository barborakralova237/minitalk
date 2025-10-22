/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   minitalk.h                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: bkralova <bkralova@student.42prague.com    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/19 21:16:21 by bkralova          #+#    #+#             */
/*   Updated: 2025/08/25 21:37:29 by bkralova         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef MINITALK_H
# define MINITALK_H

# include <unistd.h>
# include <signal.h>
# include <stdlib.h>
# include <stdint.h>

typedef struct s_buf
{
	char	*data;
	size_t	len;
	size_t	cap;
}	t_buf;

typedef struct s_state
{
	pid_t			client;
	unsigned char	byte;
	int				bit;
	t_buf			buf;
}	t_state;

typedef struct s_client
{
	volatile sig_atomic_t	ack;
}	t_client;

int		mt_atoi(const char *s);
void	mt_putnbr(int n);
void	mt_putstr(const char *s);
void	mt_putendl(const char *s);
void	mt_error(const char *msg, int exit_code);

int		buf_init(t_buf *b);
int		buf_push_char(t_buf *b, char c);
void	buf_reset(t_buf *b);
void	buf_free(t_buf *b);

#endif
