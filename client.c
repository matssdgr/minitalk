/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   client.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mgoguely <mgoguely@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/02/03 13:22:35 by mgoguely          #+#    #+#             */
/*   Updated: 2026/02/11 18:53:11 by mgoguely         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minitalk.h"

int	g_stop = 0;

void	client_handler(int sig, siginfo_t *info, void *context)
{
	(void)context;
	(void)info;
	if (sig == SIGUSR1)
		g_stop = 1;
	else if (sig == SIGUSR2)
	{
		write(1, "Sent\n", 5);
		exit(0);
	}
}

void	send_char(int pid, char c)
{
	int	i;

	i = 7;
	while (i >= 0)
	{
		g_stop = 0;
		if (((c >> i) & 1) == 1)
			kill(pid, SIGUSR2);
		else
			kill(pid, SIGUSR1);
		while (g_stop == 0)
			pause();
		i--;
	}
}

int	main(int argc, char **argv)
{
	struct sigaction	sa;
	int					pid;
	int					i;

	if (argc != 3)
		return (write(2, "Error\n", 6), 1);
	pid = ft_atoi(argv[1]);
	if (pid <= 0)
		return (write(2, "Error\n", 6), 1);
	i = 0;
	sa.sa_sigaction = client_handler;
	sa.sa_flags = SA_SIGINFO;
	if (sigaction(SIGUSR1, &sa, NULL) == -1)
		return (write(2, "Error\n", 6), 1);
	if (sigaction(SIGUSR2, &sa, NULL) == -1)
		return (write(2, "Error\n", 6), 1);
	while (argv[2][i])
	{
		send_char(pid, argv[2][i]);
		i++;
	}
	send_char(pid, '\n');
	send_char(pid, '\0');
	return (0);
}
