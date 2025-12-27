/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   utils.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: agoldber <agoldber@student.s19.be>         +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/06/24 14:13:15 by agoldber          #+#    #+#             */
/*   Updated: 2024/10/28 15:35:47 by agoldber         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../includes/pipex.h"

void	ft_exit(char *name, char *str, int n)
{
	char	*exit_message;

	exit_message = NULL;
	if (name && str)
		exit_message = ft_strjoin (name, str);
	else if (str)
		exit_message = ft_strdup(str);
	if (exit_message)
	{
		ft_putstr_fd(exit_message, 2);
		free(exit_message);
	}
	if (n != 0 && n != 1)
		free(name);
	exit(n);
}

void	free_var(t_var *var, char *message, int err)
{
	char	*exit_message;

	exit_message = NULL;
	if (!var)
		return ;
	if (message)
		exit_message = ft_strdup(message);
	if (var->path)
		free_array(var->path);
	if (var->cmd)
	{
		if (var->cmd[0])
			free_array(var->cmd[0]);
		if (var->cmd[1])
			free_array(var->cmd[1]);
		free(var->cmd);
	}
	if (err)
		ft_exit(exit_message, " : command not found\n", err);
}

void	init_var(char **av, char **env, t_var *var)
{
	int		i;

	i = 1;
	var->env = env;
	var->input_file = av[1];
	var->output_file = av[4];
	var->path = get_path(env);
	if (!var->path)
		free_var(var, NULL, 1);
	var->cmd = malloc(3 * sizeof(char ***));
	if (!var->cmd)
		free_var(var, NULL, 1);
	while (i != 3)
	{
		if (!av[i + 1][0] || ft_isspace(av[i + 1]))
			var->cmd[i - 1] = NULL;
		else
		{
			var->cmd[i - 1] = ft_split(av[i + 1], ' ');
			if (!var->cmd[i - 1])
				free_var(var, NULL, 1);
		}
		i++;
	}
	var->cmd[2] = NULL;
}

char	**get_path(char **env)
{
	char	**path;
	int		i;

	i = 1;
	if (!env || !env[0])
		return (NULL);
	path = NULL;
	while (env[i])
	{
		if (ft_strnstr(env[i], "PATH", 5))
		{
			while (*env[i] != '/')
				env[i]++;
			path = ft_split(env[i], ':');
			if (!path)
				return (NULL);
			return (path);
		}
		i++;
	}
	return (NULL);
}

char	*get_full_path(char *path, char *cmd)
{
	char	*temp;
	char	*res;

	if (*cmd == '/')
		return (ft_strdup(cmd));
	temp = ft_strjoin(path, "/");
	if (!temp)
		return (NULL);
	res = ft_strjoin(temp, cmd);
	free(temp);
	if (!res)
		return (NULL);
	return (res);
}
