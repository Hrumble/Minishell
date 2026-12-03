/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   declare_var.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ngero <ngero@student.codam.nl>             +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/03 19:49:55 by ngero             #+#    #+#             */
/*   Updated: 2026/12/03 20:25:33 by ngero            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "internal.h"
#include <stdlib.h>

static int	_declare_or_free(char *key, char *val, int exported)
{
	t_variable	*var;

	if (!key)
		return (free(val), 0);
	var = seek_variable(key);
	if (var && !val)
		return (free(key), 1);
	if (!declare_variable(key, val, exported))
		return (free(key), free(val), 0);
	if (var)
		free(key);
	return (1);
}

static char	*_parse_key(char *buf)
{
	char	*start;
	char	*end;

	start = buf;
	end = buf;
	if (ft_isdigit(*end))
		return (NULL);
	while (ft_isvar(*end))
		end++;
	if (*end && *end != '=' && !ft_isvar(*end))
		return (NULL);
	return (ft_substr(buf, 0, end - start));
}

static char	*_parse_val(char *buf)
{
	char	*start;
	char	*end;

	start = buf;
	end = buf;
	while (ft_isvar(*end))
		end++;
	if (!*end || *end != '=')
		return (NULL);
	end++;
	start = end;
	if (!*end)
		return (ft_strdup(""));
	while (*end)
		end++;
	return (ft_substr(start, 0, end - start));
}

int	parse_and_declare_var(char *buf, int exported)
{
	char	*key;
	char	*val;

	if (!buf || *buf == '=' || !*buf)
		return (0);
	key = _parse_key(buf);
	val = _parse_val(buf);
	return (_declare_or_free(key, val, exported));
}
