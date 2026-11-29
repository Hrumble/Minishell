/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   expansion_states.c                                 :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: user <ngero@student.codam.nl>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/29 22:02:13 by user              #+#    #+#             */
/*   Updated: 2026/11/29 22:16:01 by user             ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "internal.h"

int	exstate_single(t_bufexpand2 *ex, int flags)
{
	(void)flags;
	if (*ex->buf == '\'')
	{
		ex->had_quotes = 1;
		ex->buf++;
		ex->state = EX_STNONE;
		return (1);
	}
	if (!append_to_buf(ex, ex->buf++, 1, 0))
		return (0);
	return (1);
}

int	exstate_double(t_bufexpand2 *ex, int flags)
{
	(void)flags;
	if (*ex->buf == '\"')
	{
		ex->had_quotes = 1;
		ex->buf++;
		ex->state = EX_STNONE;
		return (1);
	}
	if (*ex->buf == '$' && ft_isvar(ex->buf[1]))
	{
		ex->buf++;
		if (!append_to_buf(ex, get_env_expansion(ex), -1, 1))
			return (0);
	}
	else
		if (!append_to_buf(ex, ex->buf++, 1, 0))
			return (0);
	return (1);
}

static int	_set_quote_states(t_bufexpand2 *ex)
{
	if (*ex->buf == '\'')
	{
		ex->state = EX_STSINGLE;
		ex->buf++;
		return (1);
	}
	else if (*ex->buf == '\"')
	{
		ex->state = EX_STDOUBLE;
		ex->buf++;
		return (1);
	}
	return (0);
}

int	exstate_default(t_bufexpand2 *ex, int flags)
{
	if (flags & EX_QUOTES && _set_quote_states(ex))
		;
	else if (flags & EX_ENV && *ex->buf == '$' && ft_isvar(ex->buf[1]))
	{
		ex->buf++;
		if (!append_to_buf(ex, get_env_expansion(ex), -1, 1))
			return (0);
	}
	else if (*ex->buf == ' ' && !ex->had_quotes && flags & EX_SPACES)
	{
		if (!add_expansion_to_list(ex))
			return (0);
		while (*ex->buf == ' ')
			ex->buf++;
	}
	else
		if (!append_to_buf(ex, ex->buf++, 1, 0))
			return (0);
	return (1);
}
