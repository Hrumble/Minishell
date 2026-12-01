/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ngero <ngero@student.codam.nl>             +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/10/23 14:53:48 by ngero             #+#    #+#             */
/*   Updated: 2026/11/29 11:23:30 by user             ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "internal.h"
#include "libft.h"
#include "minishell.h"
#include <fcntl.h>
#include <signal.h>
#include <unistd.h>

volatile sig_atomic_t	g_sig = 0;

int	main(int ac, char **av, char **env)
{
	int	fd;

	(void)av;
	(void)ac;
	fd = -1;
	if (ac > 1)
	{
		fd = open(av[1], O_RDONLY);
		if (fd < 0)
			return (ft_putstr_fd("metasex: No.", STDERR_FILENO), 1);
	}
	minishell(env, fd);
	return (get_exit_status());
}
