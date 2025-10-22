/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   client.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: bkralova <bkralova@student.42prague.com    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/19 21:16:13 by bkralova          #+#    #+#             */
/*   Updated: 2025/08/25 21:23:25 by bkralova         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minitalk.h"

static volatile sig_atomic_t	g_ack = 0;

static void	ack_handler(int sig)
{
	(void)sig;
	g_ack = 1;
}

static void	send_byte(pid_t pid, unsigned char c)
{
	int	bit;

	bit = 0;
	while (bit < 8)
	{
		if ((c >> bit) & 1)
			kill(pid, SIGUSR2);
		else
			kill(pid, SIGUSR1);
		usleep(500);
		bit++;
	}
}

static void	send_message(pid_t pid, const char *s)
{
	while (*s)
	{
		g_ack = 0;
		send_byte(pid, (unsigned char)*s);
		while (!g_ack)
			pause();
		s++;
	}
	g_ack = 0;
	send_byte(pid, '\0');
	while (!g_ack)
		pause();
}

int	main(int argc, char **argv)
{
	pid_t				pid;
	struct sigaction	sa;

	if (argc != 3)
		mt_error("usage: ./client <server_pid> <string>", 1);
	pid = (pid_t)mt_atoi(argv[1]);
	if (pid <= 1)
		mt_error("invalid pid", 1);
	sa.sa_handler = &ack_handler;
	sigemptyset(&sa.sa_mask);
	sa.sa_flags = 0;
	if (sigaction(SIGUSR1, &sa, NULL) == -1)
		mt_error("sigaction failed", 1);
	send_message(pid, argv[2]);
	mt_putendl("[client] delivered");
	return (0);
}
