/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lmpolo <lmpolo@student.42belgium.be>       +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/05/05 11:57:02 by lmpolo            #+#    #+#             */
/*   Updated: 2026/05/05 11:57:12 by lmpolo           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "get_next_line_bonus.h"

/*remember lecture buff size*/
static char	*read_stash(int fd, char *stash)
{
	char	*temp;
	int		octets_out;

	if (!stash)
	{
		stash = malloc(1);
		if (!stash)
			return (NULL);
		stash[0] = '\0';
	}
	temp = malloc(sizeof(char) * (BUFFER_SIZE + 1));
	if (!temp)
		return (free(stash), NULL);
	octets_out = 1;
	while (octets_out > 0 && !ft_strchr(stash, '\n'))
	{
		octets_out = read(fd, temp, BUFFER_SIZE);
		if (octets_out < 0)
			return (free(temp), free(stash), NULL);
		temp[octets_out] = '\0';
		stash = ft_strjoin(stash, temp);
		if (!stash)
			return (free(temp), NULL);
	}
	return (free(temp), stash);
}

static char	*extract_line(char *stash)
{
	char	*newline;
	char	*line;
	size_t	len;

	if (!stash || stash[0] == '\0')
		return (NULL);
	newline = ft_strchr(stash, '\n');
	if (newline)
		len = newline - stash + 1;
	else
		len = ft_strlen(stash);
	line = ft_substr(stash, 0, len);
	return (line);
}

static char	*update_stash(char *stash)
{
	char	*newline;
	char	*n_stash;

	newline = ft_strchr(stash, '\n');
	if (!newline || *(newline + 1) == '\0')
	{
		free(stash);
		return (NULL);
	}
	n_stash = ft_substr(stash, newline - stash + 1,
			ft_strlen(newline + 1));
	free(stash);
	return (n_stash);
}

char	*get_next_line(int fd)
{
	static char	*stash[MAX_FD];
	char		*line;

	if (fd < 0 || fd >= MAX_FD || BUFFER_SIZE <= 0)
	{
		if (fd >= 0 && fd < MAX_FD)
		{
			free(stash[fd]);
			stash[fd] = NULL;
		}
		return (NULL);
	}
	stash[fd] = read_stash(fd, stash[fd]);
	if (!stash[fd])
		return (NULL);
	line = extract_line(stash[fd]);
	if (!line)
		return (free(stash[fd]), stash[fd] = NULL, NULL);
	stash[fd] = update_stash(stash[fd]);
	free(stash[fd]);
	return (line);
}
#include <fcntl.h> // open
#include <stdio.h> // printf

int    main(void)
{
    int        fd;
    int        i;
    char    *line;

    fd = open("test.txt", O_RDONLY);
    if (fd < 0)
    {
        perror("Erreur d'ouverture");
        return (1);
    }
    line = get_next_line(fd);
    i = 0;
    while (line)
    {
        printf(">>> %s", line); // pas de \n car gnl le garde
        free(line);
        if (i == 1)
            line = get_next_line(-1);
        else
            line = get_next_line(fd);
        i++;
    }
    close(fd);
    return (0);
}
