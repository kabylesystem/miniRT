/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parser_objects.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ynabti <ynabti@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/07/11 16:05:52 by ynabti            #+#    #+#             */
/*   Updated: 2026/12/01 10:00:00 by ynabti           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "miniRT.h"

int	parse_sphere(char **cursor, t_scene *scene)
{
	t_object	*sp;

	sp = add_object(scene, SPHERE);
	if (sp == NULL)
		return (0);
	return (parse_vec3(cursor, &sp->pos)
		&& parse_number(cursor, &sp->diameter) && sp->diameter > 0.0
		&& parse_color(cursor, &sp->color));
}

int	parse_plane(char **cursor, t_scene *scene)
{
	t_object	*pl;

	pl = add_object(scene, PLANE);
	if (pl == NULL)
		return (0);
	return (parse_vec3(cursor, &pl->pos)
		&& parse_direction(cursor, &pl->dir)
		&& parse_color(cursor, &pl->color));
}

int	parse_cylinder(char **cursor, t_scene *scene)
{
	t_object	*cy;

	cy = add_object(scene, CYLINDER);
	if (cy == NULL)
		return (0);
	return (parse_vec3(cursor, &cy->pos)
		&& parse_direction(cursor, &cy->dir)
		&& parse_number(cursor, &cy->diameter) && cy->diameter > 0.0
		&& parse_number(cursor, &cy->height) && cy->height > 0.0
		&& parse_color(cursor, &cy->color));
}
