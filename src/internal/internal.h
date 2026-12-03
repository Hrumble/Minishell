/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   internal.h                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ngero <ngero@student.codam.nl>             +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/10/28 17:44:00 by ngero             #+#    #+#             */
/*   Updated: 2026/12/03 19:58:38 by ngero            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef INTERNAL_H
# define INTERNAL_H
# define CMDLINE_BUFSIZE 10
# define EXPANSION_SIZE 100
# define ACC_NOTFILE -1
# define ACC_NOPERM -2
# define ACC_NOEXIST -3
# define ACC_OK 0
# define EX_QUOTES 1
# define EX_ENV 2
# define EX_SPACES 4

# include "libft.h"
# include "parser.h"
# include <stddef.h>

typedef enum e_exstate
{
	EX_STNONE,
	EX_STSINGLE,
	EX_STDOUBLE,
}	t_exstate;

typedef struct s_lineinput
{
	char	*buffer;
	char	*buf_ptr;
	size_t	buf_size;
}	t_lineinput;

typedef struct s_bufexpand
{
	size_t	exsize;
	char	*expanded;
	char	*buf;
	int		flags;
}	t_bufexpand;

typedef struct s_bufexpand2
{
	t_list		*expanded;
	char		*current_ex;
	int			had_quotes;
	size_t		current_ex_size;
	char		*buf;
	t_exstate	state;
}	t_bufexpand2;

typedef struct s_variable
{
	char	*key;
	char	*value;
	int		exported;
}	t_variable;
// Gets the user input from the terminal line. 
// line editing included.
int			get_user_input(char *prompt, char *buf);
// Finds the next char that matches the char under `quote_pos`
// return (NULL) if it can't be found
char		*find_matching_char(char *quote_pos);

// Expansions

int			exstate_default(t_bufexpand2 *ex, int flags);
int			exstate_double(t_bufexpand2 *ex, int flags);
int			exstate_single(t_bufexpand2 *ex, int flags);
int			append_to_buf(t_bufexpand2 *ex, char *src,
				size_t len, int should_free);
int			alloc_expansion(t_bufexpand2 *ex);
int			resize_expansion(t_bufexpand2 *ex);
int			get_env_expansion(t_bufexpand2 *ex, int flags);
int			add_expansion_to_list(t_bufexpand2 *ex);
// Expands a buffer, but only keeps the first of the list
char		*expand_buf_single(char *buf, int flags);
// Expands the program arguments
int			expand_argv(t_ast	**prgrm);
// Expands all the redirections of a program
int			expand_redir(t_ast	**prgrm);
// sets up program expansion
t_ast		*setup_expansion(t_ast **prgrm);
// Assigns a character at pos i to the expansion buf
int			expand_assign_character(t_bufexpand *ex, char c, size_t i);
// Creates a linked list with the expanded buffer
t_list		*expand_buf(char *buf, int flags);

// Environment

// returns the vartable.
t_list		**get_vtable(void);
// returns the value of a variable inside the vtable
char		*vtable_get(char *buf);
// Returns a reference to a given variable if it exists, NULL ortherwise
t_variable	*seek_variable(char *key);
// frees the vartable
void		free_vtable(void);
// Adds the variable with the provided key and value to the vartable
// returns 0 on failure
int			declare_variable(char *key, char *val, int isexported);
// Parses and declares a variable, takes a buffer as input,
// e.g. 'test='
int			parse_and_declare_var(char *buf, int exported);
// removes the variable with key `key` from the vartable.
// returns 1 if found else 0
int			remove_variable(char *key);
// returns the environment null terminated array built from the vartable
char		**get_env(void);
// Creates a new t_variable struct with the provided key val pair
t_variable	*new_variable(char *key, char *val, int is_exported);
int			assign_expanded_argv(char	**oldav, int oldac,
				char **newav, int *newac);
// Frees a variable
void		free_variable(t_variable *var);
// converts a variable to string
char		*tostr__variable(t_variable *var);
// initializes the variable table with the provided env
t_list		**init_vtable(void);
// wether or not this variable should be exported and passed to a
// child process
int			should_add_to_env(t_variable *var);
// Checks if the user input is a declaration
int			is_declaration(char	*buf);

// Utils
// Copies a string array
char		**ft_strarrcpy(char **dest, char **arr, size_t size);
// returns a specific bit from a bitfield
int			get_bit(int field, int pos);
// sets a specific bit to 1
void		set_bit(int *field, int pos);
// sets a specific bit to 0
void		clear_bit(int *field, int pos);
// Checks access to a file with at least `mode`
int			file_access(char *path, int mode);
// Checks that a path is a file
int			is_file(char *path);
// frees a null terminated array
void		free_arr(void **arr, void (*del)(void *));
void		cleanup(t_ast **ast, char **buf);
void		set_prompt_signal(void (*prompthandler)(int));
void		set_exec_signal(void);
void		sig_heredoc_handler(int sig);
t_ast		*parse_user_input(char *input);
// Noop noop, noop noop noop noop. (Noop/Noop...)
void		lstclear_noop(void *noop);
// Initializes basics in minishell (SHLVL)
int			initialize_minishell(char *executable);

// Exit status

// returns the current exit status
int			get_exit_status(void);
// Sets the exit status
void		set_exit_status(int status);

#endif
