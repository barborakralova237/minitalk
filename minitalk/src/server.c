/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   server.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: bkralova <bkralova@student.42prague.c>     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/25 19:31:56 by bkralova          #+#    #+#             */
/*   Updated: 2025/08/28 02:56:32 by bkralova         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minitalk.h"

static t_state	*get_state(t_state *set)
{
	static t_state	*st = NULL;

	if (set != NULL)
		st = set;
	return (st);
}

static void	flush_message(t_state *st)
{
	if (st->buf.len)
		write(1, st->buf.data, st->buf.len);
	write(1, "\n", 1);
	buf_reset(&st->buf);
}

static void	sigint_handler(int sig)
{
	t_state	*st;

	(void)sig;
	st = get_state(NULL);
	buf_free(&st->buf);
	exit(0);
}

static void	sighandler(int sig, siginfo_t *info, void *ucontext)
{
	t_state	*st;

	(void)ucontext;
	st = get_state(NULL);
	if (st->client == 0)
		st->client = info->si_pid;
	if (sig == SIGUSR2)
		st->byte |= (1 << st->bit);
	st->bit++;
	if (st->bit == 8)
	{
		if (!buf_push_char(&st->buf, (char)st->byte))
			mt_error("malloc failed", 1);
		if (st->byte == '\0')
		{
			flush_message(st);
			st->client = 0;
		}
		st->byte = 0;
		st->bit = 0;
	}
	if (st->client)
		kill(st->client, SIGUSR1);
}

int	main(void)
{
	struct sigaction	sa;
	t_state				st;
	int					idle;

	buf_init(&st.buf);
	st.client = 0;
	st.byte = 0;
	st.bit = 0;
	idle = 0;
	get_state(&st);
	mt_putstr("[server] pid: ");
	mt_putnbr(getpid());
	write(1, "\n", 1);
	sa.sa_sigaction = &sighandler;
	sigemptyset(&sa.sa_mask);
	sa.sa_flags = SA_SIGINFO | SA_RESTART;
	if (sigaction(SIGUSR1, &sa, NULL) == -1
		|| sigaction(SIGUSR2, &sa, NULL) == -1)
		mt_error("sigaction failed", 1);
	signal(SIGINT, sigint_handler);
	while (1)
		sleep(1);
	buf_free(&st.buf);
	return (0);
}
