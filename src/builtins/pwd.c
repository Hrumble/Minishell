/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   pwd.c                                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ngero <ngero@student.codam.nl>             +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/03 19:29:24 by ngero             #+#    #+#             */
/*   Updated: 2026/12/03 20:14:41 by ngero            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"
#include <stdlib.h>
#include <unistd.h>

int	builtin_pwd(char **av, int ac, char **env)
{
	char	*cwd;

	(void)av;
	(void)env;
	cwd = NULL;
	if (ac > 1)
		return (ft_putstr_fd("pwd: too many arguments\n", 2), 1);
	cwd = getcwd(cwd, 0);
	if (!cwd)
		return (1);
	ft_putstr_fd(cwd, 1);
	ft_putchar_fd('\n', 1);
	free(cwd);
	return (0);
}
