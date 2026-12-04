/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parser.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ngero <ngero@student.codam.nl>             +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/10/29 20:02:49 by ngero             #+#    #+#             */
/*   Updated: 2026/11/28 19:04:52 by user             ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "parser.h"
#include "lexer.h"

int	_set_start_tokens(t_parserattr *pattr, t_lexerattr *lattr)
{
	t_result_token	res;

	res = next_token(lattr);
	if (res.out == LX_ERRQUOTE)
		return (0);
	pattr->current = res.token;
	res = next_token(lattr);
	if (res.out == LX_ERRQUOTE)
		return (0);
	pattr->next = res.token;
	return (1);

}

t_token	*consume_token(t_parserattr *pattr, t_lexerattr *lattr)
{
	t_token			*tk;
	t_result_token	res;

	if (!pattr->current)
	{
		if (!_set_start_tokens(pattr, lattr))
			return (0);
		return (pattr->current);
	}
	tk = pattr->current;
	pattr->prev = pattr->current;
	pattr->current = pattr->next;
	res = next_token(lattr);
	if (res.out == LX_ERRQUOTE)
		return (0);
	pattr->next = res.token;
	return (tk);
}

int	peek(t_parserattr *pattr, t_tokentype type)
{
	if (!pattr || !pattr->current)
		return (0);
	return (pattr->current->type == type);
}
