/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: pelseman <pelseman@student.42malaga.c      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/11 11:23:47 by pelseman          #+#    #+#             */
/*   Updated: 2025/09/11 11:23:53 by pelseman         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "get_next_line.h"
#include <limits.h>
#include <unistd.h>
#include <stdlib.h>

static int	read_loop(int fd, char *buf, char **stash)
{
	ssize_t	nread;

	nread = 1;
	while (gnl_strchr(*stash, '\n') == NULL && nread > 0)
	{
		nread = read(fd, buf, BUFFER_SIZE);
		if (nread < 0)
			return (-1);
		if (nread == 0)
			break ;
		buf[nread] = '\0';
		*stash = gnl_join_free(*stash, buf);
		if (*stash == NULL)
			return (-1);
	}
	if (nread == 0)
		return (0);
	return (1);
}

static char	*read_to_stash(int fd, char *stash)
{
	char	*buf;
	int		status;

	buf = (char *)malloc((size_t)BUFFER_SIZE + 1);
	if (buf == NULL)
	{
		free(stash);
		return (NULL);
	}
	status = read_loop(fd, buf, &stash);
	free(buf);
	if (status == -1)
	{
		free(stash);
		return (NULL);
	}
	if (status == 0 && (stash == NULL || stash[0] == '\0'))
	{
		free(stash);
		return (NULL);
	}
	return (stash);
}

static char	*extract_line(const char *stash)
{
	size_t	i;
	size_t	j;
	size_t	len;
	char	*line;

	if (stash == NULL || stash[0] == '\0')
		return (NULL);
	i = 0;
	while (stash[i] != '\0' && stash[i] != '\n')
		i++;
	if (stash[i] == '\n')
		len = i + 1;
	else
		len = i;
	line = (char *)malloc(len + 1);
	if (line == NULL)
		return (NULL);
	j = 0;
	while (j < len)
	{
		line[j] = stash[j];
		j++;
	}
	line[len] = '\0';
	return (line);
}

static char	*trim_stash(char *stash)
{
	size_t	i;
	size_t	sl;
	char	*new_stash;

	if (stash == NULL)
		return (NULL);
	i = 0;
	while (stash[i] != '\0' && stash[i] != '\n')
		i++;
	if (stash[i] == '\n')
		i++;
	sl = gnl_strlen(stash);
	if (i >= sl)
	{
		free(stash);
		return (NULL);
	}
	new_stash = gnl_substr(stash, i, sl - i);
	free(stash);
	return (new_stash);
}

char	*get_next_line(int fd)
{
	static char	*stash[OPEN_MAX];
	char		*line;

	if (fd < 0 || fd >= OPEN_MAX || BUFFER_SIZE <= 0)
		return (NULL);
	stash[fd] = read_to_stash(fd, stash[fd]);
	if (stash[fd] == NULL || stash[fd][0] == '\0')
	{
		if (stash[fd] != NULL)
		{
			free(stash[fd]);
			stash[fd] = NULL;
		}
		return (NULL);
	}
	line = extract_line(stash[fd]);
	stash[fd] = trim_stash(stash[fd]);
	return (line);
}
