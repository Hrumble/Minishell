/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   signal_utils.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: user <ngero@student.codam.nl>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/29 11:20:03 by user              #+#    #+#             */
/*   Updated: 2026/11/29 11:20:30 by user             ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <internal.h>
#include <signal.h>

void	sig_heredoc_handler(int sig)
{
	extern volatile sig_atomic_t	g_sig;

	g_sig = sig;
}

void	set_prompt_signal(void (*prompthandler)(int))
{
	signal(SIGINT, prompthandler);
	signal(SIGQUIT, SIG_DFL);
}

void	set_exec_signal(void)
{
	signal(SIGINT, SIG_IGN);
	signal(SIGQUIT, SIG_IGN);
}
