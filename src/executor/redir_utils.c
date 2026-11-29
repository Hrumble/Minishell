/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   redir_utils.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ngero <ngero@student.codam.nl>             +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/06 14:54:13 by ngero             #+#    #+#             */
/*   Updated: 2026/11/29 11:31:14 by user             ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "executor.h"
#include "lexer.h"
#include "parser.h"
#include <fcntl.h>
#include <readline/readline.h>
#include <signal.h>
#include <stdio.h>
#include <unistd.h>

int	set_redirection_stream(t_prgrmredir *redir)
{
	if (redir->type == REDIR_IN)
		return (pipe_fd_to_file(STDIN_FILENO,
					redir->target, O_RDONLY)); 
	if (redir->type == REDIR_OUT)
		return (pipe_fd_to_file(STDOUT_FILENO,
					redir->target, O_WRONLY | O_CREAT | O_TRUNC)); 
	if (redir->type == REDIR_APPENDOUT)
		return (pipe_fd_to_file(STDOUT_FILENO,
					redir->target, O_WRONLY | O_APPEND | O_CREAT)); 
	return (1);
}

int	setup_prgrm_redirections(t_ast *ast)
{
	int	rsize;

	if (!ast || ast->type != AST_PRGRM)
		return (0);
	rsize = 0;
	while (rsize < ast->s_prgrm.redir_size)
		if (!set_redirection_stream(ast->s_prgrm.redir[rsize++]))
			return (0);
	return (1);
}

int	pipe_fd_to_file(int fd, char *path, int mode)
{
	int	ffd;

	ffd = open(path, mode, 0644);
	if (ffd < 0)
		return (perror("redirection"), 0);
	if (dup2(ffd, fd) < 0)
		return (close(ffd), 0);
	close(ffd);
	return (1);
}

int	set_io_streams(int io[2])
{
	if (io[0] != STDIN_FILENO)
	{
		if (dup2(io[0], STDIN_FILENO) < 0)
			return (close(io[0]), close(io[1]), 0);
		close(io[0]);
	}
	if (io[1] != STDOUT_FILENO)
	{
		if (dup2(io[1], STDOUT_FILENO) < 0)
			return (close(io[1]), 0);
		close(io[1]);
	}
	return (1);
}

int	heredoc_rl_hook(void)
{
	extern volatile sig_atomic_t	g_sig;

	if (g_sig == SIGINT)
		rl_done = 1;
	return (0);
}
