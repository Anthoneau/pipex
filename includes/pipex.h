/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   pipex.h                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: agoldber <agoldber@student.s19.be>         +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/06/24 14:13:12 by agoldber          #+#    #+#             */
/*   Updated: 2024/10/25 17:59:37 by agoldber         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef PIPEX_H
# define PIPEX_H
# include "libft.h"
# include <stdio.h>
# include <fcntl.h>
# include <sys/wait.h>

typedef struct s_var
{
	char	**env;
	char	*input_file;
	char	*output_file;
	char	**path;
	char	***cmd;
}	t_var;

void	ft_exit(char *name, char *str, int n);
void	free_var(t_var *var, char *message, int err);
char	**get_path(char **env);
void	init_var(char **av, char **env, t_var *var);
char	*get_full_path(char *path, char *cmd);
int		forking(int pipe_fd[2], t_var *var, int fork_num, pid_t *pid);

#endif