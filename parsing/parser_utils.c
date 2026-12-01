/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parser_utils.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ynabti <ynabti@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/07/08 10:12:57 by ynabti            #+#    #+#             */
/*   Updated: 2026/12/01 10:00:00 by ynabti           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "miniRT.h"

static int	is_space(char c)
{
	return (c == ' ' || c == '\t' || c == '\r' || c == '\v' || c == '\f');
}

char	*next_token(char **cursor)
{
	char	*start;

	while (is_space(**cursor))
		(*cursor)++;
	if (**cursor == '\0')
		return (NULL);
	start = *cursor;
	while (**cursor && !is_space(**cursor))
		(*cursor)++;
	if (**cursor)
	{
		**cursor = '\0';
		(*cursor)++;
	}
	return (start);
}

int	is_same(const char *a, const char *b)
{
	int	i;

	i = 0;
	while (a[i] && a[i] == b[i])
		i++;
	return (a[i] == b[i]);
}

int	str_len(const char *s)
{
	int	len;

	len = 0;
	while (s[len])
		len++;
	return (len);
}

int	has_rt_extension(const char *path)
{
	int	len;

	len = str_len(path);
	return (len > 3 && path[len - 4] != '/' && is_same(path + len - 3, ".rt"));
}
