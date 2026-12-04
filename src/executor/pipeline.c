/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   pipeline.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: user <ngero@student.codam.nl>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/08 15:27:45 by user              #+#    #+#             */
/*   Updated: 2026/11/29 11:18:26 by user             ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "executor.h"
#include "internal.h"
#include "lexer.h"
#include "parser.h"
#include <stdlib.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <unistd.h>

void	close_io(int io[2])
{
	if (io[0] != STDIN_FILENO)
		close(io[0]);
	if (io[1] != STDOUT_FILENO)
		close(io[1]);
}

int	set_program_heredoc_io(t_ast *program, int io[2])
{
	int	file;
	int	i;

	i = 0;
	while (i < program->s_prgrm.redir_size)
	{
		if (program->s_prgrm.redir[i]->type != REDIR_HEREDOC)
		{
			i++;
			continue ;
		}
		file = write_heredoc_file(program->s_prgrm.redir[i]);
		if (file < 0)
			return (0);
		if (io[0] != STDIN_FILENO)
			close(io[0]);
		io[0] = file;
		i++;
	}
	return (1);
}

static int	_set_program_io(t_ast **programs, int io[2], int *prev)
{
	int	pipe_io[2];

	io[0] = *prev;
	io[1] = STDOUT_FILENO;
	if ((*programs)->s_prgrm.redir_size > 0)
		if (!set_program_heredoc_io(*programs, io))
			return (0);
	if (programs[1])
	{
		if (pipe(pipe_io) < 0)
			return (0);
		io[1] = pipe_io[1];
		*prev = pipe_io[0];
	}
	else
		*prev = -1;
	return (1);
}

static int	_pipe_and_execute(t_ast **programs, pid_t *processes, char **env)
{
	int	io[2];
	int	i;
	int	prev;

	prev = STDIN_FILENO;
	i = 0;
	while (programs[i])
	{
		if (!_set_program_io(programs + i, io, &prev))
			return (close_io(io), 0);
		processes[i] = fork_and_exec(programs[i], env, io, prev);
		close_io(io);
		i++;
	}
	return (i);
}

int	execute_pipeline(t_ast	*pipeline, char **env)
{
	t_ast	**programs;
	int		n_proc;
	pid_t	processes[MAX_PROCESSES];

	set_exec_signal();
	if (pipeline->type == AST_PRGRM)
		return (run_standalone_program(pipeline, env));
	programs = flatten_pipeline(pipeline);
	if (!programs)
		return (-1);
	n_proc = _pipe_and_execute(programs, processes, env);
	if (!n_proc)
		return (free(programs), -1);
	await_processes(processes, n_proc);
	return (free(programs), 1);
}
