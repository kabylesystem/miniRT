/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parser_elements.c                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ynabti <ynabti@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/07/10 13:28:06 by ynabti            #+#    #+#             */
/*   Updated: 2026/12/01 10:00:00 by ynabti           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "miniRT.h"

int	parse_ambient(char **cursor, t_scene *scene)
{
	t_ambient	*a;

	if (scene->has_ambient)
		return (0);
	scene->has_ambient = 1;
	a = &scene->ambient;
	return (parse_number(cursor, &a->ratio)
		&& a->ratio >= 0.0 && a->ratio <= 1.0
		&& parse_color(cursor, &a->color));
}

int	parse_camera(char **cursor, t_scene *scene)
{
	t_camera	*c;

	if (scene->has_camera)
		return (0);
	scene->has_camera = 1;
	c = &scene->camera;
	return (parse_vec3(cursor, &c->position)
		&& parse_direction(cursor, &c->orientation)
		&& parse_number(cursor, &c->fov)
		&& c->fov > 0.0 && c->fov < 180.0);
}

int	parse_light(char **cursor, t_scene *scene)
{
	t_light	*l;

	if (scene->has_light)
		return (0);
	scene->has_light = 1;
	l = &scene->light;
	return (parse_vec3(cursor, &l->position)
		&& parse_number(cursor, &l->brightness)
		&& l->brightness >= 0.0 && l->brightness <= 1.0
		&& parse_color(cursor, &l->color));
}
