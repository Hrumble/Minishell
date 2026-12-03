/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   environment.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: user <ngero@student.codam.nl>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/09 10:47:48 by user              #+#    #+#             */
/*   Updated: 2026/12/03 20:19:37 by ngero            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "executor.h"
#include "internal.h"
#include "libft.h"
#include <stddef.h>
#include <stdlib.h>

t_list	**get_vtable(void)
{
	static t_list	*vartable = 0;

	return (&vartable);
}

int	declare_variable(char *key, char *val, int is_exported)
{
	t_list		*new;
	t_list		**vartable;
	t_variable	*var;

	if (!key)
		return (0);
	vartable = get_vtable();
	var = seek_variable(key);
	if (var)
	{
		free(var->value);
		var->value = val;
		return (1);
	}
	var = new_variable(key, val, is_exported);
	if (!var)
		return (0);
	new = ft_lstnew(var);
	if (!new)
		return (free(var), 0);
	ft_lstadd_back(vartable, new);
	return (1);
}

int	remove_variable(char *key)
{
	t_list		*sk;
	int			index;
	t_list		**vartable;

	if (!key)
		return (0);
	vartable = get_vtable();
	sk = *vartable;
	index = 0;
	while (sk && ft_strcmp(((t_variable *)sk->content)->key, key))
	{
		sk = sk->next;
		index++;
	}
	if (!sk)
		return (0);
	ft_lstremove(vartable, index, (void *)free_variable);
	return (1);
}

char	**get_env(void)
{
	t_list	*vartable;
	size_t	i;
	size_t	lstsize;
	char	**env;

	vartable = *get_vtable();
	lstsize = ft_lstsize(vartable);
	env = malloc((lstsize + 1) * sizeof(char *));
	if (!env)
		return (0);
	i = 0;
	while (vartable)
	{
		if (should_add_to_env((t_variable *)vartable->content))
		{
			env[i] = tostr__variable(vartable->content);
			if (!env[i])
				return (free_split(env), NULL);
			i++;
		}
		vartable = vartable->next;
	}
	env[i] = 0;
	return (env);
}

char	*vtable_get(char *buf)
{
	t_variable	*var;
	t_list		*vtable;

	if (!buf)
		return (0);
	if (!ft_strcmp(buf, "?"))
		return (ft_itoa(get_exit_status()));
	vtable = *get_vtable();
	while (vtable)
	{
		var = (t_variable *)vtable->content;
		if (!ft_strcmp(buf, var->key))
			if (var->value)
				return (ft_strdup(var->value));
		vtable = vtable->next;
	}
	return (0);
}
