/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   environment_utils2.c                               :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: user <ngero@student.codam.nl>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/21 23:07:14 by user              #+#    #+#             */
/*   Updated: 2026/12/07 17:36:05 by ngero            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "internal.h"
#include "lexer.h"
#include "libft.h"
#include <stdlib.h>

t_variable	*seek_variable(char *key)
{
	t_list	*sk;

	sk = *get_vtable();
	while (sk)
	{
		if (!ft_strcmp(key, ((t_variable *)sk->content)->key))
			return (sk->content);
		sk = sk->next;
	}
	return (NULL);
}

int	should_add_to_env(t_variable *var)
{
	return (var->exported && var->value != NULL);
}

int	is_declaration(char	*buf)
{
	while (ft_isspace(*buf))
		buf++;
	if (ft_isdigit(*buf) || !ft_isvar(*buf))
		return (0);
	while (ft_isvar(*buf))
		buf++;
	if (*buf != '=')
		return (0);
	return (1);
}
