/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line_bonus.c                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: garslan <garslan@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/04 14:37:06 by garslan           #+#    #+#             */
/*   Updated: 2025/07/10 17:46:09 by garslan          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "get_next_line_bonus.h"

char	*ft_support(int rdcount, char *buf, char	*temp_text)
{
	if (rdcount < 0)
	{
		free(temp_text);
		return (NULL);
	}
	if (rdcount == 0)
	{
		return (temp_text);
	}
	return (buf);
}

char	*find_line(int fd, char *temp_text)
{
	int		rdcount;
	char	*buf;
	char	*temp_temp;
	char	*control;

	rdcount = 1;
	buf = (char *)malloc(sizeof(char) * (BUFFER_SIZE + 1));
	if (!buf)
		return (NULL);
	while (rdcount != 0 && !ft_if_null(temp_text))
	{
		rdcount = read(fd, buf, BUFFER_SIZE);
		control = ft_support(rdcount, buf, temp_text);
		if (control == NULL)
			break ;
		buf[rdcount] = '\0';
		temp_temp = temp_text;
		temp_text = ft_strjoin(temp_temp, buf);
		free(temp_temp);
	}
	free(buf);
	return (temp_text);
}

char	*seperate_line(char *temp_text)
{
	int		i;
	char	*ret;
	int		j;

	i = 0;
	if (!*temp_text)
		return (NULL);
	while (temp_text[i] != '\n' && temp_text[i])
		i++;
	if (temp_text[i] == '\n')
		i++;
	ret = (char *)malloc(i + 1);
	if (!ret)
		return (NULL);
	j = -1;
	while (++j < i)
		ret[j] = temp_text[j];
	ret[j] = '\0';
	return (ret);
}

char	*get_next_line(int fd)
{
	static char	*temp_text[4096];
	char		*line;

	if (fd < 0 || BUFFER_SIZE <= 0)
	{
		free(temp_text[fd]);
		return (NULL);
	}
	temp_text[fd] = find_line(fd, temp_text[fd]);
	if (!temp_text[fd])
		return (NULL);
	line = seperate_line(temp_text[fd]);
	temp_text[fd] = cut_line(temp_text[fd]);
	return (line);
}
