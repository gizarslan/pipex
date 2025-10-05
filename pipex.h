/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   pipex.h                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: garslan <garslan@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/20 12:22:32 by garslan           #+#    #+#             */
/*   Updated: 2025/10/05 12:51:46 by garslan          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef PIPEX_H
# define PIPEX_H

# include "libft/libft.h"
# include <unistd.h>
# include <stdlib.h>

void	ft_free(char **cmd_args);
char	*find_half_path(char *env[]);
char	*find_full_path(char **punc_paths, char **command_args);
char	*find_path(char *av, char *env[]);
void	execute_execve(char *av_i, char **env);
void	first_process(int *fd, int temp_pipe_fd, char *av_i, char **env);
void	last_process(int temp_pipe_fd, int outfile_fd, char *av_i, char **env);
void	ft_close(int infile_fd, int outfile_fd, int fd_0, int fd_1);

#endif