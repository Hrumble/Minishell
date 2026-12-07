/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   lexer.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ngero <ngero@student.codam.nl>             +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/10/28 17:47:04 by ngero             #+#    #+#             */
/*   Updated: 2026/11/28 18:48:37 by user             ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <stddef.h>
#include "lexer.h"
#include "libft.h"

static t_token	*_get_single_char_token(t_lexerattr *attr)
{
	if (*attr->ptr == '|')
		return (new_token(TK_PIPE, 0, 0, attr->arena));
	if (*attr->ptr == '<')
	{
		if (*(attr->ptr + 1) == '<')
			return (attr->ptr++, new_token_redir(REDIR_HEREDOC, attr->arena));
		return (new_token_redir(REDIR_IN, attr->arena));
	}
	if (*attr->ptr == '>')
	{
		if (*(attr->ptr + 1) == '>')
			return (attr->ptr++, new_token_redir(REDIR_APPENDOUT, attr->arena));
		return (new_token_redir(REDIR_OUT, attr->arena));
	}
	return (0);
}

static int	_walk_quotes(t_lexerattr *lattr)
{
	char	quote_char;

	quote_char = *lattr->ptr++;
	while (*lattr->ptr != quote_char && *lattr->ptr)
		lattr->ptr++;
	return (*lattr->ptr == quote_char);
}

// hello
// "hello"
// 'hello'
// "hey it's me! 'test'"
// "hello""test"
// he'l'lo
// test='cunt'
// test='test'"hello"
static t_token	*_get_wrd_token(t_lexerattr *lattr, int *out)
{
	char	*wrd_start;

	wrd_start = 0;
	while (ft_iswrd(*lattr->ptr) || ft_isquotes(*lattr->ptr))
	{
		if (!wrd_start)
			wrd_start = lattr->ptr;
		if (ft_isquotes(*lattr->ptr))
			if (!_walk_quotes(lattr))
				*out = LX_ERR;
		if (!*lattr->ptr)
			return (0);
		lattr->ptr++;
	}
	if (wrd_start)
		return (new_token(TK_WRD, wrd_start,
				lattr->ptr - wrd_start, lattr->arena));
	if (*lattr->ptr != '\0')
		*out = LX_ERR;
	return (0);
}

t_result_token	next_token(t_lexerattr *attr)
{
	t_token	*new_token;
	int		out;

	out = LX_EOL;
	while (ft_isspace(*attr->ptr))
		attr->ptr++;
	if (!*attr->ptr)
		return ((t_result_token){0, LX_EOL});
	new_token = _get_single_char_token(attr);
	if (new_token)
		return (attr->ptr++, (t_result_token){new_token, 0});
	return ((t_result_token){_get_wrd_token(attr, &out), out});
}
