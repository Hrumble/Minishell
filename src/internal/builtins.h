/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   builtins.h                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ngero <ngero@student.codam.nl>             +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/10/27 19:14:45 by ngero             #+#    #+#             */
/*   Updated: 2026/12/03 19:32:58 by ngero            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef BUILTINS_H
# define BUILTINS_H
# define PATH_MARGIN 30

int	builtin_echo(char **av, int ac, char **env);
int	builtin_cd(char **av, int ac, char **env);
int	builtin_exit(char **av, int ac, char **env);
int	builtin_which(char **av, int ac, char **env);
int	builtin_export(char **av, int ac, char **env);
int	builtin_unset(char **av, int ac, char **env);
int	builtin_env(char **av, int ac, char **env);
int	builtin_pwd(char **av, int ac, char **env);

// Implicits

int	implicit_builtin_declare(char **av, int ac, char **env);

#endif
