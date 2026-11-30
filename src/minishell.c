/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   minishell.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ngero <ngero@student.codam.nl>             +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/10/26 17:58:51 by ngero             #+#    #+#             */
/*   Updated: 2026/11/29 11:23:22 by user             ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "executor.h"
#include "ft_printf.h"
#include "internal.h"
#include "minishell.h"
#include "libft.h"
#include "parser.h"
#include <signal.h>
#include <stddef.h>
#include <stdlib.h>
#include <unistd.h>
#include <readline/readline.h>
#include <readline/history.h>

static void	_sig_prompt_handler(int signum)
{
	if (signum == SIGINT)
	{
		ft_putchar('\n');
		rl_on_new_line();
		rl_replace_line("", 0);
		rl_redisplay();
		history_set_pos(0);
		set_exit_status(130);
	}
}

static int	_exec_ast(t_ast **ast, char **buf)
{
	char		**varenv;

	varenv = get_env();
	if (!varenv)
		return (cleanup(ast, buf), 1);
	execute_pipeline(*ast, varenv);
	free_split(varenv);
	return (1);
}

static int	_read_loop(void)
{
	t_ast	*ast;
	char	*buf;

	set_prompt_signal(_sig_prompt_handler);
	buf = readline("\001\033[33\002mmetasex>\001\033[0m\002 ");
	if (!buf)
		return (free(buf), 0);
	if (!*buf)
		return (free(buf), 1);
	add_history(buf);
	ast = parse_user_input(buf);
	if (!ast)
		return (free(buf), 1);
	_exec_ast(&ast, &buf);
	return (cleanup(&ast, &buf), 1);
}

int	minishell(char **env)
{
	(void)env;
	if (!init_vtable())
		return (0);
	using_history();
	while (_read_loop())
		;
	clear_history();
	free_vtable();
	ft_putstr_fd("Bye bye...\n", 2);
	return (1);
}
