/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line_bonus.h                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: garslan <garslan@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/04 14:37:09 by garslan           #+#    #+#             */
/*   Updated: 2025/07/10 17:35:52 by garslan          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef GET_NEXT_LINE_BONUS_H
# define GET_NEXT_LINE_BONUS_H

# ifndef BUFFER_SIZE
#  define BUFFER_SIZE 42
# endif

# include <unistd.h>
# include <stdlib.h>

char	*ft_support(int rdcount, char *buf, char	*temp_text);
char	*find_line(int fd, char *temp_text);
char	*seperate_line(char *temp_text);
char	*ft_strjoin(char *s1, char *s2);
int		ft_strlen(const char *str);
int		ft_if_null(char *s);
char	*cut_line(char *text);
char	*ft_calloc(int count);
char	*get_next_line(int fd);

#endif