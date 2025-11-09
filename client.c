/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   client.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ayonal <ayonal@student.42istanbul.com.t    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/09 16:12:52 by ayonal            #+#    #+#             */
/*   Updated: 2025/11/09 16:12:52 by ayonal           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minitalk.h"

volatile sig_atomic_t	g_ack;

void	ack_handler(int signum)
{
	(void)signum;
	g_ack = 1;
}

void	send_signal(char c, pid_t pid)
{
	int	i;

	i = 7;
	while (i >= 0)
	{
		if ((c >> i) & 1)
			kill(pid, SIGUSR2);
		else
			kill(pid, SIGUSR1);
		while (!g_ack)
			pause();
		g_ack = 0;
		i--;
	}
}

int	main(int argc, char **argv)
{
	pid_t				pid;
	char				*str;
	int					i;
	struct sigaction	sa;

	i = 0;
	if (argc != 3)
	{
		write(1, "./client server_pid message\n", 27);
		return (0);
	}
	pid = ft_atoi(argv[1]);
	str = argv[2];
	sa.sa_handler = ack_handler;
	sa.sa_flags = 0;
	sigemptyset(&sa.sa_mask);
	sigaction(SIGUSR1, &sa, NULL);
	while (str[i] != '\0')
	{
		send_signal(str[i], pid);
		i++;
	}
	send_signal('\0', pid);
}
