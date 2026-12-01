/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   file_load.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ynabti <ynabti@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/07/06 11:24:33 by ynabti            #+#    #+#             */
/*   Updated: 2026/12/01 10:00:00 by ynabti           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "miniRT.h"

static char	*append(char *old, size_t len, char *buf, size_t n)
{
	char	*res;
	size_t	i;

	res = malloc(len + n + 1);
	if (res != NULL)
	{
		i = 0;
		while (i < len)
		{
			res[i] = old[i];
			i++;
		}
		while (i < len + n)
		{
			res[i] = buf[i - len];
			i++;
		}
		res[i] = '\0';
	}
	free(old);
	return (res);
}

static char	*read_all(int fd)
{
	char	buf[4096];
	char	*res;
	size_t	len;
	ssize_t	n;

	res = append(NULL, 0, buf, 0);
	len = 0;
	n = read(fd, buf, sizeof(buf));
	while (res != NULL && n > 0)
	{
		res = append(res, len, buf, n);
		len += n;
		n = read(fd, buf, sizeof(buf));
	}
	if (n < 0)
	{
		free(res);
		return (NULL);
	}
	return (res);
}

char	*read_file(const char *path)
{
	int		fd;
	char	*content;

	fd = open(path, O_RDONLY);
	if (fd < 0)
		return (NULL);
	content = read_all(fd);
	close(fd);
	return (content);
}
