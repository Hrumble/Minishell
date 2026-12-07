/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   expand.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ngero <ngero@student.codam.nl>             +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/10/30 16:17:38 by ngero             #+#    #+#             */
/*   Updated: 2026/11/29 22:31:50 by user             ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "internal.h"
#include "lexer.h"
#include "libft.h"
#include "parser.h"
#include <unistd.h>
#include <stddef.h>
#include <stdlib.h>

static int	_assign_expanded_argv(char	**oldav, int oldac,
				char **newav, int *newac)
{
	t_list	*expanded;
	t_list	*sk;
	int		i;

	i = 0;
	*newac = 0;
	while (i < oldac)
	{
		expanded = expand_buf(oldav[i], EX_QUOTES | EX_ENV | EX_SPACES);
		sk = expanded;
		while (sk)
		{
			if (sk->content != NULL)
			{
				newav[(*newac)] = ft_strdup(sk->content);
				if (!newav[(*newac)++])
					return (ft_lstclear(&expanded, free), 0);
			}
			sk = sk->next;
		}
		ft_lstclear(&expanded, free);
		i++;
	}
	return (1);
}

static int	_assign_expanded_redir(t_prgrmredir **redirs, int size)
{
	char	*expanded_target;
	int		i;

	i = 0;
	while (i < size)
	{
		if (redirs[i]->type == REDIR_HEREDOC)
			expanded_target = redirs[i]->target;
		else
		{
			expanded_target = expand_buf_single(
					redirs[i]->target, EX_QUOTES | EX_ENV | EX_SPACES);
			if (!expanded_target)
				return (ft_putstr_fd("redirection: ambiguous redirect\n",
						STDERR_FILENO), 0);
			free(redirs[i]->target);
		}
		redirs[i]->target = expanded_target;
		i++;
	}
	return (1);
}

int	expand_argv(t_ast	**prgrm)
{
	t_ast	*n_prgrm;

	n_prgrm = setup_expansion(prgrm);
	if (!n_prgrm)
		return (0);
	if (!_assign_expanded_argv((*prgrm)->s_prgrm.argv,
			(*prgrm)->s_prgrm.ac, n_prgrm->s_prgrm.argv,
			&n_prgrm->s_prgrm.ac))
		return (free(n_prgrm), 0);
	free_prgrm(prgrm);
	*prgrm = n_prgrm;
	return (1);
}

int	expand_redir(t_ast	**prgrm)
{
	return (_assign_expanded_redir((*prgrm)->s_prgrm.redir,
			(*prgrm)->s_prgrm.redir_size));
}
