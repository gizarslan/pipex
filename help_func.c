/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   help_func.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: garslan <garslan@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/20 12:17:13 by garslan           #+#    #+#             */
/*   Updated: 2025/10/05 12:51:36 by garslan          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "pipex.h"

void	ft_free(char **cmd_args)
{
	int	i;

	i = 0;
	if (cmd_args)
	{
		while (cmd_args[i])
		{
			free(cmd_args[i]);
			i++;
		}
		free(cmd_args);
	}
}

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
		exit(1);
	}
}
