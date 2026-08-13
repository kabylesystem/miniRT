/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   file_load.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: naly <naly@student.42.fr>                  +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/08/13 10:00:00 by naly              #+#    #+#             */
/*   Updated: 2026/08/13 10:00:00 by naly             ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "miniRT.h"

static void	copy_bytes(char *dst, const char *src, size_t n)
{
	size_t	i;

	i = 0;
	while (i < n)
	{
		dst[i] = src[i];
		i++;
	}
}

static char	*grow_buffer(char *old, size_t total, size_t new_cap)
{
	char	*res;

	res = malloc(new_cap + 1);
	if (res == NULL)
		return (free(old), NULL);
	copy_bytes(res, old, total);
	free(old);
	return (res);
}

static char	*ensure_cap(char *res, size_t total, size_t *cap, size_t need)
{
	if (total + need <= *cap)
		return (res);
	*cap = *cap * 2 + need;
	return (grow_buffer(res, total, *cap));
}

static char	*read_all(int fd)
{
	char	buffer[4096];
	char	*res;
	size_t	total;
	size_t	cap;
	ssize_t	n;

	cap = 4096;
	total = 0;
	res = malloc(cap + 1);
	if (res == NULL)
		return (NULL);
	n = read(fd, buffer, sizeof(buffer));
	while (n > 0)
	{
		res = ensure_cap(res, total, &cap, (size_t)n);
		if (res == NULL)
			return (NULL);
		copy_bytes(res + total, buffer, (size_t)n);
		total += (size_t)n;
		n = read(fd, buffer, sizeof(buffer));
	}
	if (n < 0)
		return (free(res), NULL);
	res[total] = '\0';
	return (res);
}

int	mini_rt_read_file(const char *path, char **content)
{
	int	fd;

	if (content == NULL || mini_rt_has_rt_extension(path) == 0)
		return (0);
	*content = NULL;
	fd = open(path, O_RDONLY);
	if (fd < 0)
		return (0);
	*content = read_all(fd);
	close(fd);
	if (*content == NULL)
		return (0);
	return (1);
}
