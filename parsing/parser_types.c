/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parser_types.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ynabti <ynabti@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/07/09 09:53:41 by ynabti            #+#    #+#             */
/*   Updated: 2026/12/01 10:00:00 by ynabti           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "miniRT.h"

int	parse_vec3(char **cursor, t_vec3 *vec)
{
	double	v[3];

	if (parse_triplet(cursor, v) == 0)
		return (0);
	*vec = vec3_new(v[0], v[1], v[2]);
	return (1);
}

int	parse_direction(char **cursor, t_vec3 *dir)
{
	if (parse_vec3(cursor, dir) == 0)
		return (0);
	if (fabs(dir->x) > 1.0 || fabs(dir->y) > 1.0 || fabs(dir->z) > 1.0)
		return (0);
	if (vec3_length(*dir) < EPSILON)
		return (0);
	*dir = vec3_normalize(*dir);
	return (1);
}

int	parse_color(char **cursor, t_color *color)
{
	double	v[3];
	int		i;

	if (parse_triplet(cursor, v) == 0)
		return (0);
	i = 0;
	while (i < 3)
	{
		if (v[i] < 0.0 || v[i] > 255.0 || v[i] != (int)v[i])
			return (0);
		i++;
	}
	color->r = (int)v[0];
	color->g = (int)v[1];
	color->b = (int)v[2];
	return (1);
}
