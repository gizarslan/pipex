/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_itoa.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: garslan <garslan@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/06/01 21:44:25 by garslan           #+#    #+#             */
/*   Updated: 2025/06/12 18:31:42 by garslan          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"

static int	ft_countstep(long temp)
{
	unsigned int	counter;

	counter = 0;
	if (temp == 0)
		return (1);
	if (temp < 0)
	{
		counter++;
		temp = -temp;
	}
	while (temp)
	{
		temp = temp / 10;
		counter++;
	}
	return (counter);
}

char	*ft_itoa(int n)
{
	char	*str;
	int		len;
	long	temp;

	temp = n;
	len = ft_countstep(temp);
	str = (char *)malloc(sizeof(char) * (len + 1));
	if (!str)
		return (NULL);
	str[len] = '\0';
	len--;
	if (temp < 0)
		str[0] = '-';
	if (temp == 0)
		str[0] = '0';
	while (temp)
	{
		if (temp < 0)
			str[len] = ((temp % 10) * -1) + '0';
		else if (temp > 0)
			str[len] = ((temp % 10)) + '0';
		len--;
		temp /= 10;
	}
	return (str);
}
