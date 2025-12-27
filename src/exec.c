/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   exec.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: agoldber <agoldber@student.s19.be>         +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/06/24 14:12:48 by agoldber          #+#    #+#             */
/*   Updated: 2024/10/26 19:34:00 by agoldber         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../includes/pipex.h"

void	execution(t_var *var, int num)
{
	char	*full_path;
	int		i;

	i = 0;
	while (var->path[i])
	{
		full_path = get_full_path(var->path[i], var->cmd[num][0]);
		if (!full_path)
			free_var(var, var->cmd[num][0], 127);
		if (execve(full_path, var->cmd[num], var->env) == -1)
		{
			free(full_path);
			if (var->cmd[num][0][0] == '/' || !var->path[++i])
				free_var(var, var->cmd[num][0], 127);
		}
	}
}

void	first_child(int pipe_fd[2], t_var *var, int num)
{
	int		fd;

	if (!var->cmd[num] || !var->cmd[num][0])
		free_var(var, NULL, 1);
	fd = open(var->input_file, O_RDONLY, 0777);
	if (fd == -1)
	{
		free_var(var, NULL, 0);
		ft_exit(var->input_file, " : permission denied\n", 1);
	}
	dup2(fd, 0);
	dup2(pipe_fd[1], 1);
	close(pipe_fd[0]);
	close(pipe_fd[1]);
	close(fd);
	execution(var, num);
}

void	second_child(int pipe_fd[2], t_var *var, int num)
{
	int		fd;

	if (!var->cmd[num] || !var->cmd[num][0])
		free_var(var, NULL, 1);
	fd = open(var->output_file, O_WRONLY | O_CREAT | O_TRUNC, 0777);
	if (fd == -1)
	{
		free_var(var, NULL, 0);
		ft_exit(var->output_file, " : permission denied\n", 1);
	}
	dup2(fd, 1);
	dup2(pipe_fd[0], 0);
	close(pipe_fd[0]);
	close(pipe_fd[1]);
	close(fd);
	execution(var, num);
}

int	forking(int pipe_fd[2], t_var *var, int fork_num, pid_t *pid)
{
	*pid = 0;
	*pid = fork();
	if (*pid == -1)
	{
		ft_putstr_fd("Fork failed\n", 2);
		return (0);
	}
	if (!*pid && !fork_num)
		first_child(pipe_fd, var, fork_num);
	else if (!*pid && fork_num)
		second_child(pipe_fd, var, fork_num);
	return (1);
}
