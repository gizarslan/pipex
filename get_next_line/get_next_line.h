/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line.h                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: garslan <garslan@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/04 14:37:20 by garslan           #+#    #+#             */
/*   Updated: 2025/07/10 17:34:56 by garslan          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef GET_NEXT_LINE_H
# define GET_NEXT_LINE_H

# ifndef BUFFER_SIZE
#  define BUFFER_SIZE 42
# endif

# include <unistd.h>
# include <stdlib.h>

char	*ft_support(int rdcount, char *buf, char	*temp_text);
char	*find_line(int fd, char *temp_text);
char	*seperate_line(char *temp_text);
char	*ft_strjoin(const char *s1, const char *s2);
size_t	ft_strlen(const char *str);
int		ft_if_null(char *s);
char	*cut_line(char *text);
char	*ftf_calloc(int count);
char	*get_next_line(int fd);

#endif