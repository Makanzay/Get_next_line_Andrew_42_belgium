/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line_utils_bonus.c                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lmpolo <lmpolo@student.42belgium.be>       +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/05/05 11:58:12 by lmpolo            #+#    #+#             */
/*   Updated: 2026/05/08 15:00:01 by lmpolo           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "get_next_line_bonus.h"

size_t	ft_strlen(const char *str)
{
	size_t	i;

	if (!str)
		return (0);
	i = 0;
	while (str[i])
		i++;
	return (i);
}

/*looking after a character*/
char	*ft_strchr(const char *str, int c)
{
	size_t	i;

	if (!str)
		return (NULL);
	i = 0;
	while (str[i])
	{
		if (str[i] == (char)c)
			return ((char *)&str[i]);
		i++;
	}
	if ((char)c == '\0')
		return ((char *)&str[i]);
	return (NULL);
}

char	*ft_strjoin(char *str1, char *str2)
{
	char	*res;
	int		i;
	int		j;
	int		len1;

	len1 = ft_strlen(str1);
	res = malloc(sizeof(char) * (len1 + ft_strlen(str2) + 1));
	if (!res)
		return (free(str1), NULL);
	i = -1;
	while (str1[++i])
		res[i] = str1[i];
	j = -1;
	while (str2[++j])
		res[i + j] = str2[j];
	res[i + j] = '\0';
	free(str1);
	return (res);
}

char	*ft_substr(char *str, unsigned int start, size_t len)
{
	char	*res;
	size_t	i;
	size_t	slen;

	if (!str)
		return (NULL);
	slen = ft_strlen(str);
	if (start >= slen)
	{
		res = malloc(1);
		if (!res)
			return (NULL);
		res[0] = '\0';
		return (res);
	}
	if (len > slen - start)
		len = slen - start;
	res = malloc(sizeof(char) * (len + 1));
	if (!res)
		return (NULL);
	i = -1;
	while (++i < len)
		res[i] = str[start + i];
	res[i] = '\0';
	return (res);
}
