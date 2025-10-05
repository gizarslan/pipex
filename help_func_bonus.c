/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   help_func_bonus.c                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: garslan <garslan@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/20 14:02:25 by garslan           #+#    #+#             */
/*   Updated: 2025/10/05 12:52:10 by garslan          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <sys/wait.h>
#include "pipex_bonus.h"

char	*find_half_path(char *env[])
{
	char	*half_path;
	int		i;

	half_path = NULL;
	i = 0;
	while (env[i])
	{
		if (ft_strncmp(env[i], "PATH=", 5) == 0)
		{
			half_path = env[i] + 5;
			break ;
		}
		i++;
	}
	if (!half_path)
		return (NULL);
	return (half_path);
}

char	*find_full_path(char **punc_paths, char **command_args)
{
	char	*full_path;
	char	*tmp;
	int		i;

	i = -1;
	while (punc_paths[++i])
	{
		tmp = ft_strjoin(punc_paths[i], "/");
		if (!tmp)
			return (NULL);
		full_path = ft_strjoin(tmp, command_args[0]);
		free(tmp);
		if (!full_path)
			return (NULL);
		if (access(full_path, X_OK) == 0)
		{
			ft_free(punc_paths);
			ft_free(command_args);
			return (full_path);
		}
		free(full_path);
	}
	ft_free(punc_paths);
	ft_free(command_args);
	return (NULL);
}

char	*find_path(char *av, char *env[])
{
	char	*half_path;
	char	**punc_paths;
	char	*full_path;
	char	**command_args;

	half_path = find_half_path(env);
	if (half_path == NULL)
		return (NULL);
	command_args = ft_split(av, ' ');
	if (!command_args || !command_args[0])
	{
		ft_free(command_args);
		return (NULL);
	}	
	punc_paths = ft_split(half_path, ':');
	if (!punc_paths)
	{
		ft_free(command_args);
		return (NULL);
	}
	full_path = find_full_path(punc_paths, command_args);
	if (!full_path)
		return (NULL);
	return (full_path);
}

void	mid_process(int *fd, int temp_pipe_fd, char *av_i, char **env)
{
	pid_t	pid;

	if (pipe(fd) == -1)
		exit (1);
	pid = fork();
	if (pid == -1)
		exit (1);
	if (pid == 0)
	{
		close(fd[0]);
		if (dup2(temp_pipe_fd, STDIN_FILENO) == -1)
			exit (1);
		if (dup2(fd[1], STDOUT_FILENO) == -1)
			exit (1);
		execute_execve(av_i, env);
	}
	else
	{
		waitpid(pid, NULL, 0);
		close(fd[1]);
		temp_pipe_fd = fd[0];
	}
}

void	last_process(int temp_pipe_fd, int outfile_fd, char *av_i, char **env)
{
	pid_t	pid;

	pid = fork();
	if (pid == -1)
		exit (1);
	if (pid == 0)
	{
		if (dup2(temp_pipe_fd, STDIN_FILENO) == -1)
			exit (1);
		if (dup2(outfile_fd, STDOUT_FILENO) == -1)
			exit (1);
		execute_execve(av_i, env);
		close(temp_pipe_fd);
	}
	else
	{
		waitpid(pid, NULL, 0);
	}
}
