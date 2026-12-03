/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   expansion_states.c                                 :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: user <ngero@student.codam.nl>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/29 22:02:13 by user              #+#    #+#             */
/*   Updated: 2026/12/03 20:08:03 by ngero            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "internal.h"

int	exstate_single(t_bufexpand2 *ex, int flags)
{
	(void)flags;
	ex->had_quotes = 1;
	if (*ex->buf == '\'')
	{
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
	ex->had_quotes = 1;
	if (*ex->buf == '\"')
	{
		ex->buf++;
		ex->state = EX_STNONE;
		return (1);
	}
	if (*ex->buf == '$' && ft_isvar(ex->buf[1]))
	{
		ex->buf++;
		if (!get_env_expansion(ex, flags))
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
		if (!get_env_expansion(ex, flags))
			return (0);
	}
	else
		if (!append_to_buf(ex, ex->buf++, 1, 0))
			return (0);
	return (1);
}
