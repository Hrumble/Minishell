/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   utils.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: user <ngero@student.codam.nl>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/15 17:14:13 by user              #+#    #+#             */
/*   Updated: 2026/11/29 22:08:47 by user             ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "executor.h"
#include "internal.h"
#include "parser.h"
#include <signal.h>
#include <stdlib.h>
#include <time.h>

void	free_arr(void **arr, void (*del)(void *))
{
	void	**sk;

	sk = arr;
	while (*sk)
		del(*sk++);
	free(arr);
}

void	cleanup(t_ast **ast, char **buf)
{
	free_ast(ast);
	free(*buf);
	*buf = 0;
}

t_ast	*parse_user_input(char *input)
{
	t_ast	*ast;

	ast = parse_ast(input);
	if (!ast)
	{
		set_exit_status(2);
		return (ft_putstr_fd("metasex: parse error\n", 2), NULL);
	}
	if (!ast_map(&ast, expand_argv)
		|| !ast_map(&ast, expand_redir))
		free_ast(&ast);
	return (ast);
}

void	lstclear_noop(void *a)
{
	(void)a;
}
