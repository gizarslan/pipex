/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   pipex_bonus.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: garslan <garslan@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/20 13:32:22 by garslan           #+#    #+#             */
/*   Updated: 2025/10/05 12:50:01 by garslan          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "get_next_line/get_next_line.h"
#include <fcntl.h>
#include <stdio.h>
#include "pipex_bonus.h"

void	execute_execve(char *av_i, char **env)
{
	char	**cmd_args;
	char	*path;

	path = NULL;
	cmd_args = ft_split(av_i, ' ');
	if (!cmd_args || !cmd_args[0])
	{
		ft_free(cmd_args);
		write(2, "empty command\n", 14);
		exit(127);
	}
	path = find_path(cmd_args[0], env);
	if (!path)
	{
		write(2, "not found\n", 10);
		ft_free(cmd_args);
		free(path);
		exit(127);
	}
	if (execve(path, cmd_args, env) == -1)
	{
		ft_free(cmd_args);
		free(path);
	}
}

void	read_line(char *av[], int temp_fd)
{
	char	*line;

	write(1, "> ", 2);
	line = get_next_line(STDIN_FILENO);
	while (line != NULL)
	{
		if (ft_strncmp(line, av[2], ft_strlen(av[2])) == 0
			&& line[ft_strlen(av[2])] == '\n')
		{
			free(line);
			get_next_line(-1);
			break ;
		}
		write(1, "> ", 2);
		write(temp_fd, line, ft_strlen(line));
		free(line);
		line = get_next_line(STDIN_FILENO);
	}
}

int	ft_bonus(char *av[])
{
	int		temp_fd;

	temp_fd = open(".here_doc", O_WRONLY | O_CREAT | O_APPEND, 0644);
	if (temp_fd < 0)
	{
		perror("open temp file");
		return (-1);
	}
	read_line(av, temp_fd);
	temp_fd = open(".here_doc", O_RDONLY);
	if (temp_fd < 0)
	{
		perror("close open file");
		return (-1);
	}
	unlink (".here_doc");
	return (temp_fd);
}

void	ft_mandatory(int ac, char *av[], char *env[], int infile_fd)
{
	int	outfile_fd;
	int	temp_pipe_fd;
	int	fd[2];
	int	i;

	i = ft_is_heredoc(ac, av, infile_fd, &outfile_fd);
	temp_pipe_fd = infile_fd;
	while (i < ac - 2)
	{
		mid_process(fd, temp_pipe_fd, av[i], env);
		temp_pipe_fd = fd[0];
		i++;
	}
	last_process(temp_pipe_fd, outfile_fd, av[i], env);
	close(outfile_fd);
}

int	main(int ac, char *av[], char *env[])
{
	int	infile_fd;

	if (ac < 5)
		return (write(2, "wrong arguments count\n", 22));
	if (ac >= 6 && ft_strncmp(av[1], "here_doc", 9) == 0)
	{
		infile_fd = ft_bonus(av);
		if (infile_fd < 0)
			return (-1);
		ft_mandatory(ac, av, env, infile_fd);
		close(infile_fd);
	}
	else
	{
		infile_fd = open(av[1], O_RDONLY);
		if (infile_fd < 0)
			return (-1);
		ft_mandatory(ac, av, env, infile_fd);
		close(infile_fd);
	}
	return (0);
}
