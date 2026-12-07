/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   exit.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ngero <ngero@student.codam.nl>             +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/10/28 10:47:10 by ngero             #+#    #+#             */
/*   Updated: 2026/12/07 17:35:57 by ngero            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"
#include "internal.h"
#include <stdint.h>
#include <stdlib.h>

static int	_validate_integer(char *buf)
{
	if (*buf == '-' || *buf == '+')
		buf++;
	while (ft_isspace(*buf))
		buf++;
	while (*buf)
		if (!ft_isdigit(*buf++))
			return (0);
	return (1);
}

static int	_is_zero(char *buf)
{
	while (*buf)
		if (*buf++ != '0')
			return (0);
	return (1);
}

int	builtin_exit(char **av, int ac, char **env)
{
	int	code;

	(void)env;
	code = 0;
	if (ac == 1)
		exit(get_exit_status());
	if (ac > 2)
		return (ft_putstr_fd("exit: too many arguments\n", 2), 1);
	if (!_validate_integer(av[1]))
		return (ft_putstr_fd("exit: numeric argument required\n", 2), 2);
	code = ft_atoi(av[1]);
	if (!_is_zero(av[1]) && code == 0)
		exit(2);
	exit((uint8_t)code);
}
