/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   pipex.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: garslan <garslan@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/20 12:01:36 by garslan           #+#    #+#             */
/*   Updated: 2025/10/05 12:51:30 by garslan          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <sys/wait.h>
#include <fcntl.h>
#include <stdio.h>
#include "pipex.h"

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
		ft_free(punc_paths);
		return (NULL);
	}
	full_path = find_full_path(punc_paths, command_args);
	if (!full_path)
		return (NULL);
	return (full_path);
}

void	first_process(int *fd, int infile_fd, char *av_i, char **env)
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
		if (dup2(infile_fd, STDIN_FILENO) == -1)
			exit (1);
		if (dup2(fd[1], STDOUT_FILENO) == -1)
			exit (1);
		execute_execve(av_i, env);
	}
	else
	{
		waitpid(pid, NULL, 0);
		close(fd[1]);
		infile_fd = fd[0];
	}
}

void	last_process(int infile_fd, int outfile_fd, char *av_i, char **env)
{
	pid_t	pid;

	pid = fork();
	if (pid == -1)
		exit(1);
	if (pid == 0)
	{
		if (dup2(infile_fd, STDIN_FILENO) == -1)
			exit (1);
		if (dup2(outfile_fd, STDOUT_FILENO) == -1)
			exit (1);
		execute_execve(av_i, env);
		close(infile_fd);
	}
	else
		waitpid(pid, NULL, 0);
}

int	main(int ac, char *av[], char *env[])
{
	int	infile_fd;
	int	outfile_fd;
	int	fd[2];

	if (ac != 5)
		return (write(1, "wrong arguments count\n", 22));
	infile_fd = open(av[1], O_RDONLY);
	if (infile_fd < 0)
	{
		perror("open infile");
		return (-1);
	}
	outfile_fd = open(av[ac - 1], O_CREAT | O_RDWR | O_TRUNC, 0644);
	if (outfile_fd < 0)
	{
		perror("open outfile");
		close(infile_fd);
		return (-1);
	}
	first_process(fd, infile_fd, av[2], env);
	infile_fd = fd[0];
	last_process(infile_fd, outfile_fd, av[3], env);
	close(outfile_fd);
	close(infile_fd);
	return (0);
}
