/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   expand_utils2.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: user <ngero@student.codam.nl>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/29 16:03:50 by user              #+#    #+#             */
/*   Updated: 2026/12/07 17:36:22 by ngero            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "internal.h"
#include "lexer.h"
#include "libft.h"
#include <stddef.h>
#include <stdlib.h>

static char	*_get_envvar_name(t_bufexpand2 *ex)
{
	int		i;
	char	env_name[50];

	i = 0;
	while (ft_isvar(*ex->buf) && *ex->buf != '$')
	{
		env_name[i++] = *ex->buf++;
		if (ex->buf[-1] == '?')
			break ;
	}
	env_name[i] = 0;
	return (vtable_get(env_name));
}

int	get_env_expansion(t_bufexpand2 *ex, int flags)
{
	char	*var;
	char	*sk;

	var = _get_envvar_name(ex);
	if (!var)
		return (1);
	sk = var;
	while (*sk)
	{
		if (ft_isspace(*sk) && !ex->had_quotes && flags & EX_SPACES)
		{
			if (!add_expansion_to_list(ex))
				return (free(var), 0);
			while (ft_isspace(*sk))
				sk++;
		}
		else if (!append_to_buf(ex, sk++, 1, 0))
			return (free(var), 0);
	}
	return (free(var), 1);
}

int	resize_expansion(t_bufexpand2 *ex)
{
	char	*new;

	new = ft_realloc(ex->current_ex,
			ex->current_ex_size * 2, ex->current_ex_size);
	if (!new)
		return (0);
	ft_bzero(&new[ex->current_ex_size], ex->current_ex_size);
	ex->current_ex = new;
	ex->current_ex_size = ex->current_ex_size * 2;
	return (1);
}

int	alloc_expansion(t_bufexpand2 *ex)
{
	ex->current_ex = ft_calloc(sizeof(char), ft_strlen(ex->buf) + 1);
	if (!ex->current_ex)
		return (0);
	ex->current_ex_size = ft_strlen(ex->buf) + 1;
	return (1);
}

int	append_to_buf(t_bufexpand2 *ex, char *src, size_t len, int should_free)
{
	size_t	i;
	size_t	current_len;
	char	*expanded_str;

	if (!src)
		return (1);
	if (!ex->current_ex)
		if (!alloc_expansion(ex))
			return (0);
	if ((int)len == -1)
		len = ft_strlen(src);
	current_len = ft_strlen(ex->current_ex);
	while (current_len + len >= ex->current_ex_size)
		resize_expansion(ex);
	i = 0;
	expanded_str = &ex->current_ex[current_len];
	while (i++ < len)
		*expanded_str++ += *src++;
	*expanded_str = 0;
	if (should_free)
		free(&src[-i + 1]);
	return (1);
}
