/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line_utils.c                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: garslan <garslan@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/04 14:37:15 by garslan           #+#    #+#             */
/*   Updated: 2025/07/10 17:17:36 by garslan          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "get_next_line.h"

char	*ft_strjoin(const char *temp_text, const char *buf)
{
	size_t	i;
	size_t	j;
	char	*dest;

	i = ft_strlen(temp_text);
	j = ft_strlen(buf);
	dest = (char *)malloc(i + j + 1);
	if (!dest)
	{
		free(dest);
		return (NULL);
	}
	i = 0;
	j = 0;
	while (temp_text != NULL && temp_text[i])
	{
		dest[i] = temp_text[i];
		i++;
	}
	while (buf != NULL && buf[j])
		dest[i++] = buf[j++];
	dest[i] = '\0';
	return (dest);
}

size_t	ft_strlen(const char *str)
{
	int	i;

	i = 0;
	if (str == NULL)
		return (0);
	while (str[i])
	{
		i++;
	}
	return (i);
}

int	ft_if_null(char *s)
{
	int	i;

	i = 0;
	if (!s)
		return (0);
	while (s[i])
	{
		if (s[i] == '\n')
			return (1);
		i++;
	}
	return (0);
}

char	*cut_line(char *text)
{
	int		i;
	int		j;
	char	*ret;

	i = 0;
	while (text[i] != '\n' && text[i])
		i++;
	if (text[i] == '\0')
	{
		free(text);
		return (0);
	}
	i++;
	j = ft_strlen(text);
	ret = (char *)ftf_calloc(j - i + 1);
	if (!ret)
		return (NULL);
	j = 0;
	while (text[i])
		ret[j++] = text[i++];
	ret[j] = '\0';
	free(text);
	return (ret);
}

char	*ftf_calloc(int count)
{
	char	*a;
	int		i;

	i = 0;
	a = malloc(count);
	if (!a)
		return (NULL);
	while (i < count)
		a[i++] = '\0';
	return (a);
}
