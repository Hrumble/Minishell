/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   heredoc.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: user <ngero@student.codam.nl>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/12 08:58:19 by user              #+#    #+#             */
/*   Updated: 2026/11/29 22:26:37 by user             ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "executor.h"
#include "ft_printf.h"
#include "internal.h"
#include "lexer.h"
#include "libft.h"
#include "parser.h"
#include <fcntl.h>
#include <readline/readline.h>
#include <signal.h>
#include <stddef.h>
#include <stdlib.h>
#include <unistd.h>

static int	_is_delim(char *buf, char *delim)
{
	if (!buf)
		return (0);
	return (!ft_strcmp(buf, delim));
}

// Expands the delimiter and returns 1 if the delimiter was in quotes
// 0 otherwise
static int	_expand_delimiter(char **delim)
{
	char	*expanded;
	size_t	len;

	len = ft_strlen(*delim);
	expanded = expand_buf_single(*delim, EX_QUOTES);
	if (!expanded)
		return (-1);
	*delim = expanded;
	return (ft_strlen(expanded) == len);
}

// Reads a line, returns the expanded buffer, or NULL on EOF
static char	*_read_and_expand(char *delim, int should_expand)
{
	char							*expanded;
	char							*buf;
	extern volatile sig_atomic_t	g_sig;

	buf = readline("> ");
	if (g_sig == SIGINT)
		return (free(buf), NULL);
	if (!buf)
	{
		ft_putstr_fd("warning: heredoc delimited by EOF\n", 2);
		return (NULL);
	}
	if (_is_delim(buf, delim))
		return (free(buf), NULL);
	if (should_expand)
	{
		expanded = expand_buf_single(buf, EX_ENV);
		free(buf);
		if (!expanded)
			return (ft_strdup(""));
		return (expanded);
	}
	return (buf);
}

static int	_read_until_delim(int fd, char *delim)
{
	char							*buf;
	int								should_expand;
	extern volatile sig_atomic_t	g_sig;

	should_expand = _expand_delimiter(&delim);
	if (should_expand < 0)
		return (0);
	buf = _read_and_expand(delim, should_expand);
	while (buf)
	{
		if (g_sig == SIGINT)
		{
			free(buf);
			set_exit_status(130);
			break ;
		}
		write(fd, buf, ft_strlen(buf));
		write(fd, "\n", 1);
		free(buf);
		buf = _read_and_expand(delim, should_expand);
	}
	free(delim);
	return (1);
}

int	write_heredoc_file(t_prgrmredir *heredoc_redir)
{
	int								pipe_io[2];
	extern volatile sig_atomic_t	g_sig;

	if (!heredoc_redir || heredoc_redir->type != REDIR_HEREDOC)
		return (-1);
	if (pipe(pipe_io) < 0)
		return (-1);
	rl_event_hook = heredoc_rl_hook;
	set_prompt_signal(sig_heredoc_handler);
	_read_until_delim(pipe_io[1], heredoc_redir->target);
	rl_event_hook = NULL;
	close(pipe_io[1]);
	if (g_sig == SIGINT)
	{
		close(pipe_io[0]);
		g_sig = 0;
		return (-1);
	}
	return (pipe_io[0]);
}
