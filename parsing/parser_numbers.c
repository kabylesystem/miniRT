/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parser_numbers.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ynabti <ynabti@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/07/08 14:37:14 by ynabti            #+#    #+#             */
/*   Updated: 2026/12/01 10:00:00 by ynabti           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "miniRT.h"

static int	is_digit(char c)
{
	return (c >= '0' && c <= '9');
}

static int	read_digits(char **s, double *value, double *div)
{
	int	count;

	count = 0;
	while (is_digit(**s))
	{
		*value = *value * 10.0 + (**s - '0');
		*div = *div * 10.0;
		(*s)++;
		count++;
	}
	return (count);
}

static int	read_double(char **s, double *value)
{
	double	sign;
	double	div;

	sign = 1.0;
	if (**s == '-' || **s == '+')
	{
		if (**s == '-')
			sign = -1.0;
		(*s)++;
	}
	*value = 0.0;
	div = 1.0;
	if (read_digits(s, value, &div) == 0)
		return (0);
	div = 1.0;
	if (**s == '.')
	{
		(*s)++;
		if (read_digits(s, value, &div) == 0)
			return (0);
	}
	*value = *value * sign / div;
	return (1);
}

int	parse_triplet(char **cursor, double v[3])
{
	char	*tok;
	int		i;

	tok = next_token(cursor);
	if (tok == NULL)
		return (0);
	i = 0;
	while (i < 3)
	{
		if (read_double(&tok, &v[i]) == 0)
			return (0);
		if (i < 2 && *tok != ',')
			return (0);
		if (i < 2)
			tok++;
		i++;
	}
	return (*tok == '\0');
}

int	parse_number(char **cursor, double *value)
{
	char	*tok;

	tok = next_token(cursor);
	if (tok == NULL || read_double(&tok, value) == 0)
		return (0);
	return (*tok == '\0');
}
