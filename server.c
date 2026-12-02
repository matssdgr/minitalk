/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   server.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mgoguely <mgoguely@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/02/01 17:46:39 by mgoguely          #+#    #+#             */
/*   Updated: 2026/02/10 15:23:21 by mgoguely         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minitalk.h"

void	server_handler(int signal, siginfo_t *info, void *context)
{
	static int				count_bits = 0;
	static unsigned char	c = 0;

	(void)context;
	if (signal == SIGUSR1)
		c = (c << 1);
	if (signal == SIGUSR2)
		c = (c << 1) | 1;
	count_bits++;
	if (count_bits == 8)
	{
		write(1, &c, 1);
		if (c == '\0')
			kill(info->si_pid, SIGUSR2);
		count_bits = 0;
		c = 0;
	}
	kill(info->si_pid, SIGUSR1);
}

int	main(int argc, char **argv)
{
	struct sigaction	sa;
	int					pid;

	(void)argv;
	if (argc != 1)
		return (write(2, "Error\n", 6), 1);
	pid = getpid();
	ft_putnbr(pid);
	write(1, "\n", 1);
	sa.sa_sigaction = server_handler;
	sa.sa_flags = SA_SIGINFO;
	if (sigaction(SIGUSR1, &sa, NULL) == -1)
		return (write(2, "Error\n", 6), 1);
	if (sigaction(SIGUSR2, &sa, NULL) == -1)
		return (write(2, "Error\n", 6), 1);
	while (1)
		pause();
	return (0);
}
