/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parser_utils.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ynabti <ynabti@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/07/08 10:12:57 by ynabti            #+#    #+#             */
/*   Updated: 2026/08/12 13:49:36 by ynabti           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "miniRT.h"

void	skip_spaces(char **cursor)
{
	if (cursor == NULL || *cursor == NULL)
		return ;
	while (**cursor == ' ' || **cursor == '\t' || **cursor == '\r'
		|| **cursor == '\n' || **cursor == '\f' || **cursor == '\v'
		|| **cursor == ',')
		(*cursor)++;
}

char	*next_token(char **cursor)
{
	char	*start;

	if (cursor == NULL || *cursor == NULL)
		return (NULL);
	skip_spaces(cursor);
	if (**cursor == '\0')
		return (NULL);
	start = *cursor;
	while (**cursor != '\0' && **cursor != ' ' && **cursor != '\t'
		&& **cursor != '\r' && **cursor != '\n' && **cursor != '\f'
		&& **cursor != '\v' && **cursor != ',')
		(*cursor)++;
	if (**cursor != '\0')
	{
		**cursor = '\0';
		(*cursor)++;
	}
	return (start);
}

int	parse_int_token(char **cursor, int *value)
{
	char	*tok;
	int		i;
	long	sign;
	long	res;

	tok = next_token(cursor);
	if (tok == NULL)
		return (0);
	i = 0;
	sign = parse_sign(tok, &i);
	if (parse_digit(tok[i]) < 0)
		return (0);
	res = 0;
	while (parse_digit(tok[i]) >= 0)
	{
		res = res * 10 + parse_digit(tok[i]);
		if (res * sign > INT_MAX || res * sign < INT_MIN)
			return (0);
		i++;
	}
	if (tok[i] != '\0')
		return (0);
	*value = (int)(res * sign);
	return (1);
}

int	mini_rt_has_rt_extension(const char *path)
{
	size_t	len;

	if (path == NULL)
		return (0);
	len = 0;
	while (path[len] != '\0')
		len++;
	if (len < 3)
		return (0);
	if (path[len - 3] != '.')
		return (0);
	if (path[len - 2] != 'r')
		return (0);
	if (path[len - 1] != 't')
		return (0);
	return (1);
}
