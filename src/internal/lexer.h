/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   lexer.h                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ngero <ngero@student.codam.nl>             +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/10/28 17:47:12 by ngero             #+#    #+#             */
/*   Updated: 2026/11/28 18:47:33 by user             ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef LEXER_H
# define LEXER_H

# include "arena.h"
# include <stddef.h>
# define LX_EOL 0
# define LX_ERRQUOTE -1

typedef enum e_tokentype
{
	TK_WRD,
	TK_QUOTES,
	TK_PIPE,
	TK_REDIR,
}	t_tokentype;

typedef enum e_redirtype
{
	REDIR_IN,
	REDIR_OUT,
	REDIR_APPENDOUT,
	REDIR_HEREDOC,
}	t_redirtype;

// The `buf` stands for the entire buffer.
// The `ptr` is the ptr to the current lexer position within the buffer
// The `ptr_index` is the position (excluding ignored chars like ' ')
// of the ptr inside the buffer.
// The `flag` is a list of flags for the current status
// flags (from right to left):
//
// 0: is_in_quotes
typedef struct s_lexerattr
{
	t_arena	**arena;
	char	*buf;
	char	*ptr;
	int		flags : 1;
	int		ptr_index;
}	t_lexerattr;

typedef struct s_atom
{
	char	*ptr;
	size_t	size;
}	t_atom;

typedef struct s_defatom
{
	t_atom	key;
	t_atom	val;
}	t_defatom;

typedef struct s_token
{
	t_tokentype	type;
	union
	{
		t_atom		atom;
		t_redirtype	redir_type;
	};
}	t_token;

typedef struct s_result_token
{
	t_token	*token;
	int		out;
}	t_result_token;

// Returns the next token in the string
t_result_token	next_token(t_lexerattr *attr);
// Returns a new heap allocated token struct
t_token			*new_token(t_tokentype type, char *ptr, size_t size,
					t_arena **arena);
// Returns a new heap allocated redir token
t_token			*new_token_redir(t_redirtype type, t_arena **arena);
// Returns a new allocated lexer attribute
t_lexerattr		*new_lexerattr(char *buf, t_arena **arena);

// Utils
int				ft_iswrd(int c);
int				ft_isvar(int c);
int				ft_isquotes(int c);

// frees a token
void			free_token(t_token **tk);

#endif
