/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   utils2.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ngero <ngero@student.codam.nl>             +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/02 10:58:31 by ngero             #+#    #+#             */
/*   Updated: 2026/12/02 13:27:03 by ngero            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "internal.h"
#include "libft.h"
#include <unistd.h>

static char	*_get_executable_path(char	*executable)
{
	char	*sk;
	char	cwd[1024];

	if (*executable == '/')
		return (ft_strdup(executable));
	getcwd(cwd, 1024);
	sk = cwd;
	while (*sk)
		sk++;
	while (*executable == '.' && !ft_isalnum(executable[1]))
		executable++;
	while (*executable)
		*sk++ = *executable++;
	*sk = 0;
	return (ft_strdup(cwd));
}

static int	_init_shlvl(void)
{
	int			lvl;
	t_variable	*shlvl;

	shlvl = seek_variable("SHLVL");
	if (!shlvl)
		declare_variable(ft_strdup("SHLVL"), ft_itoa(1), 1);
	lvl = ft_atoi(shlvl->value);
	return (declare_variable("SHLVL", ft_itoa(lvl + 1), 1));
}

int	initialize_minishell(char *executable)
{
	int			ok;

	if (!_init_shlvl())
		return (0);
	if (seek_variable("SHELL"))
		ok = declare_variable("SHELL",
				_get_executable_path(executable), 1);
	else
		ok = declare_variable(ft_strdup("SHELL"),
				_get_executable_path(executable), 1);
	return (ok);
}
