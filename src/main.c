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
#include "minishell.h"
#include <signal.h>

volatile sig_atomic_t	g_sig = 0;

int	main(int ac, char **av, char **env)
{
	(void)av;
	(void)ac;
	minishell(env);
	return (get_exit_status());
}
