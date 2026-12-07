/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   expand_utils.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ngero <ngero@student.codam.nl>             +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/10/30 16:47:57 by ngero             #+#    #+#             */
/*   Updated: 2026/11/29 22:31:22 by user             ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"
#include "internal.h"
#include "parser.h"
#include <stddef.h>
#include <stdlib.h>

t_ast	*setup_expansion(t_ast **prgrm)
{
	t_ast	*n_prgrm;

	if (!prgrm || !*prgrm || (*prgrm)->type != AST_PRGRM)
		return (0);
	n_prgrm = new_astprgrm();
	if (!n_prgrm)
		return (0);
	n_prgrm->s_prgrm.redir_size = (*prgrm)->s_prgrm.redir_size;
	if (!prgrm_redircpy(n_prgrm->s_prgrm.redir, (*prgrm)->s_prgrm.redir,
			(*prgrm)->s_prgrm.redir_size))
		return (free(n_prgrm), (void *)0);
	return (n_prgrm);
}

int	new_bufexpand(t_bufexpand2 *ex, char *buf)
{
	ex->buf = buf;
	ex->expanded = NULL;
	ex->current_ex = ft_calloc(sizeof(char), ft_strlen(buf) + 1);
	ex->current_ex_size = ft_strlen(buf) + 1;
	ex->state = EX_STNONE;
	ex->had_quotes = 0;
	return (ex->current_ex != NULL);
}

int	add_expansion_to_list(t_bufexpand2 *ex)
{
	t_list	*new;

	if (ft_strlen(ex->current_ex) == 0 && !ex->had_quotes)
	{
		free(ex->current_ex);
		new = ft_lstnew(NULL);
	}
	else
		new = ft_lstnew(ex->current_ex);
	if (!new)
		return (0);
	ft_lstadd_back(&ex->expanded, new);
	ex->current_ex = NULL;
	return (1);
}

t_list	*expand_buf(char *buf, int flags)
{
	int				(*const states[3])(t_bufexpand2 *, int flags) = {
		exstate_default,
		exstate_single,
		exstate_double,
	};
	t_bufexpand2			ex;

	if (!new_bufexpand(&ex, buf))
		return (0);
	while (*ex.buf)
	{
		if (!states[ex.state](&ex, flags))
			return (ft_lstclear(&ex.expanded, free),
				free(ex.current_ex), NULL);
	}
	if (ex.current_ex)
		add_expansion_to_list(&ex);
	return (ex.expanded);
}

char	*expand_buf_single(char *buf, int flags)
{
	char	*single;
	t_list	*expanded;

	expanded = expand_buf(buf, flags);
	if (!expanded || expanded->next)
		return (ft_lstclear(&expanded, free), NULL);
	single = expanded->content;
	ft_lstclear(&expanded->next, free);
	ft_lstdelone(expanded, lstclear_noop);
	return (single);
}
