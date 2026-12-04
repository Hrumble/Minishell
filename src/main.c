/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ngero <ngero@student.codam.nl>             +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/10/23 14:53:48 by ngero             #+#    #+#             */
/*   Updated: 2026/12/02 13:14:16 by ngero            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "internal.h"
#include "libft.h"
#include "minishell.h"
#include <fcntl.h>
#include <signal.h>
#include <unistd.h>

volatile sig_atomic_t	g_sig = 0;

int	main(int ac, char **av)
{
	int	fd;

	fd = -1;
	if (ac > 1)
	{
		fd = open(av[1], O_RDONLY);
		if (fd < 0)
			return (ft_putstr_fd("metasex: failed to open file\n",
						STDERR_FILENO), 1);
	}
	if (!init_vtable() || !initialize_minishell(av[0]))
		return (0);
	minishell(fd);
	return (get_exit_status());
}
