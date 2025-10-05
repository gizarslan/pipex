/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   pipex_bonus.h                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: garslan <garslan@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/20 13:50:30 by garslan           #+#    #+#             */
/*   Updated: 2025/10/05 12:49:41 by garslan          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef PIPEX_BONUS_H
# define PIPEX_BONUS_H

# include <unistd.h>
# include <stdlib.h>
# include "libft/libft.h"

void	ft_free(char **cmd_args);
char	*find_half_path(char *env[]);
char	*find_full_path(char **punc_paths, char **command_args);
char	*find_path(char *av, char *env[]);
void	execute_execve(char *av_i, char **env);
void	mid_process(int *fd, int temp_pipe_fd, char *av_i, char **env);
void	last_process(int temp_pipe_fd, int outfile_fd, char *av_i, char **env);
void	ft_mandatory(int ac, char *av[], char *env[], int infile_fd);
int		ft_is_heredoc(int ac, char *av[], int infile_fd, int *outfile_fd);

#endif