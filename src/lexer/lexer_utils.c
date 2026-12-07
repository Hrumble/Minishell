/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   lexer_utils.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ngero <ngero@student.codam.nl>             +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/10/29 21:17:48 by ngero             #+#    #+#             */
/*   Updated: 2026/12/07 17:44:50 by ngero            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"

int	ft_isvar(int c)
{
	return (ft_isalnum(c) || c == '_' || c == '?');
}

int	ft_iswrd(int c)
{
	return (c && !ft_isspace(c) && !ft_isinstr(c, "<>|"));
}

int	ft_isquotes(int c)
{
	return (c == '\'' || c == '"');
}
