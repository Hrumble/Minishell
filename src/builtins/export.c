/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   export.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: user <ngero@student.codam.nl>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/09 10:12:53 by user              #+#    #+#             */
/*   Updated: 2026/12/03 19:58:43 by ngero            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "internal.h"
#include "libft.h"
#include <stddef.h>

int	builtin_export(char **av, int ac, char **env)
{
	int	ok;
	int	i;

	(void)env;
	if (ac < 2)
		return (ft_putstr_fd("export: missing variable\n", 2), 1);
	ok = 0;
	i = 1;
	while (i < ac)
	{
		if (!parse_and_declare_var(av[i], 1))
		{
			ft_putstr_fd("export: `", 2);
			ft_putstr_fd(av[i], 2);
			ft_putstr_fd("\" not a valid identifier\n", 2);
			ok = 1;
		}
		i++;
	}
	return (ok);
}
