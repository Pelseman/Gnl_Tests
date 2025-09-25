/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line_utils.c                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: pelseman <pelseman@student.42malaga.c      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/07 19:26:10 by pelseman          #+#    #+#             */
/*   Updated: 2025/09/09 23:47:24 by pelseman         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "get_next_line.h"
#include <stdlib.h>

size_t	gnl_strlen(const char *s)
{
	size_t	i;

	if (s == NULL)
		return (0);
	i = 0;
	while (s[i] != '\0')
		i++;
	return (i);
}

char	*gnl_strchr(const char *s, int c)
{
	unsigned char	cc;

	if (s == NULL)
		return (NULL);
	cc = (unsigned char)c;
	while (*s != '\0')
	{
		if ((unsigned char)*s == cc)
			return ((char *)s);
		s++;
	}
	if (cc == '\0')
		return ((char *)s);
	return (NULL);
}

char	*gnl_strdup(const char *s)
{
	size_t	len;
	size_t	i;
	char	*dup;

	if (s == NULL)
		return (NULL);
	len = gnl_strlen(s);
	dup = (char *)malloc(len + 1);
	if (dup == NULL)
		return (NULL);
	i = 0;
	while (i < len)
	{
		dup[i] = s[i];
		i++;
	}
	dup[len] = '\0';
	return (dup);
}

char	*gnl_substr(const char *s, size_t start, size_t len)
{
	size_t	sl;
	size_t	i;
	char	*sub;

	if (s == NULL)
		return (NULL);
	sl = gnl_strlen(s);
	if (start >= sl)
		len = 0;
	else if (len > sl - start)
		len = sl - start;
	sub = (char *)malloc(len + 1);
	if (sub == NULL)
		return (NULL);
	i = 0;
	while (i < len)
	{
		sub[i] = s[start + i];
		i++;
	}
	sub[len] = '\0';
	return (sub);
}

char	*gnl_join_free(char *s1, const char *s2)
{
	size_t	len1;
	size_t	len2;
	size_t	i;
	char	*out;

	len1 = gnl_strlen(s1);
	len2 = gnl_strlen(s2);
	out = (char *)malloc(len1 + len2 + 1);
	if (out != NULL)
	{
		i = 0;
		while (i < len1)
		{
			out[i] = s1[i];
			i++;
		}
		while (i < len1 + len2)
		{
			out[i] = s2[i - len1];
			i++;
		}
		out[len1 + len2] = '\0';
	}
	free(s1);
	return (out);
}
