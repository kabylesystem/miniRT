/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parser_atoi.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ynabti <ynabti@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/07/08 14:37:14 by ynabti            #+#    #+#             */
/*   Updated: 2026/08/12 14:02:53 by ynabti           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "miniRT.h"

int	parse_digit(char c)
{
	if (c < '0' || c > '9')
		return (-1);
	return (c - '0');
}

int	parse_sign(const char *s, int *i)
{
	int	sign;

	sign = 1;
	if (s[*i] == '+' || s[*i] == '-')
	{
		if (s[*i] == '-')
			sign = -1;
		(*i)++;
	}
	return (sign);
}

static double	int_part(const char *s, int *i)
{
	double	res;

	res = 0.0;
	while (parse_digit(s[*i]) >= 0)
	{
		res = res * 10.0 + parse_digit(s[*i]);
		(*i)++;
	}
	return (res);
}

static double	frac_part(const char *s, int *i)
{
	double	res;
	double	div;

	res = 0.0;
	div = 1.0;
	while (parse_digit(s[*i]) >= 0)
	{
		res = res * 10.0 + parse_digit(s[*i]);
		div = div * 10.0;
		(*i)++;
	}
	return (res / div);
}

int	parse_double_token(char **cursor, double *value)
{
	char	*tok;
	int		i;
	int		sign;
	double	res;

	tok = next_token(cursor);
	if (tok == NULL)
		return (0);
	i = 0;
	sign = parse_sign(tok, &i);
	if (parse_digit(tok[i]) < 0)
		return (0);
	res = int_part(tok, &i);
	if (tok[i] == '.')
	{
		i++;
		res = res + frac_part(tok, &i);
	}
	if (tok[i] != '\0')
		return (0);
	*value = res * sign;
	return (1);
}
