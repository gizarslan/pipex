/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   help_help_func_bonus.c                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: garslan <garslan@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/21 12:20:11 by garslan           #+#    #+#             */
/*   Updated: 2025/10/05 12:50:12 by garslan          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <fcntl.h>
#include <stdio.h>
#include "pipex_bonus.h"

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

void	ft_error(int infile_fd)
{
	perror("open outfile");
	close(infile_fd);
	exit(1);
}

int	ft_is_heredoc(int ac, char *av[], int infile_fd, int *outfile_fd)
{
	if (ac >= 6 && ft_strncmp(av[1], "here_doc", 9) == 0)
	{
		*outfile_fd = open(av[ac - 1], O_CREAT | O_RDWR | O_APPEND, 0644);
		if (*outfile_fd < 0)
			ft_error(infile_fd);
		return (3);
	}
	else
	{
		*outfile_fd = open(av[ac - 1], O_CREAT | O_RDWR | O_TRUNC, 0644);
		if (*outfile_fd < 0)
			ft_error(infile_fd);
		return (2);
	}
}
