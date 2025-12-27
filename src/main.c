/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: agoldber <agoldber@student.s19.be>         +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/10/14 17:22:40 by agoldber          #+#    #+#             */
/*   Updated: 2024/10/25 18:01:42 by agoldber         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../includes/pipex.h"

int	main(int ac, char **av, char **env)
{
	int		pipe_fd[2];
	t_var	var;
	int		status;
	pid_t	first;
	pid_t	second;

	if (ac != 5)
		ft_exit(NULL, "Try this : ./pipex infile cmd1 cmd2 outfile\n", 1);
	if (!env || !env[0])
		ft_exit(NULL, "\n", 1);
	if (pipe(pipe_fd) == -1)
		ft_exit(NULL, "Fails to create pipe\n", 1);
	status = 0;
	init_var(av, env, &var);
	if (forking(pipe_fd, &var, 0, &first) && forking(pipe_fd, &var, 1, &second))
	{
		close(pipe_fd[0]);
		close(pipe_fd[1]);
		waitpid(first, &status, 0);
		waitpid(second, &status, 0);
	}
	free_var(&var, NULL, 0);
	return (WEXITSTATUS(status));
}
