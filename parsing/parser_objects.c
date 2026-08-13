/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parser_objects.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ynabti <ynabti@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/07/11 16:05:52 by ynabti            #+#    #+#             */
/*   Updated: 2026/08/12 14:38:49 by ynabti           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "miniRT.h"

int	parse_sphere_line(char **cursor, t_scene *scene)
{
	t_object	*object;

	object = malloc(sizeof(*object));
	if (object == NULL)
		return (0);
	object->type = OBJ_SPHERE;
	if (parse_vec3_token(cursor, &object->data.sphere.center) == 0)
		return (free(object), 0);
	if (parse_double_token(cursor, &object->data.sphere.diameter) == 0)
		return (free(object), 0);
	if (object->data.sphere.diameter <= 0.0)
		return (free(object), 0);
	if (parse_color_token(cursor, &object->data.sphere.color) == 0)
		return (free(object), 0);
	return (scene_add_object(scene, object));
}

int	parse_plane_line(char **cursor, t_scene *scene)
{
	t_object	*object;

	object = malloc(sizeof(*object));
	if (object == NULL)
		return (0);
	object->type = OBJ_PLANE;
	if (parse_vec3_token(cursor, &object->data.plane.point) == 0)
		return (free(object), 0);
	if (parse_vec3_token(cursor, &object->data.plane.normal) == 0)
		return (free(object), 0);
	object->data.plane.normal = vec3_normalize(object->data.plane.normal);
	if (vec3_length(object->data.plane.normal) == 0.0)
		return (free(object), 0);
	if (parse_color_token(cursor, &object->data.plane.color) == 0)
		return (free(object), 0);
	return (scene_add_object(scene, object));
}

static int	read_cylinder(char **cursor, t_cylinder *cyl)
{
	if (parse_vec3_token(cursor, &cyl->center) == 0)
		return (0);
	if (parse_vec3_token(cursor, &cyl->axis) == 0)
		return (0);
	cyl->axis = vec3_normalize(cyl->axis);
	if (vec3_length(cyl->axis) == 0.0)
		return (0);
	if (parse_double_token(cursor, &cyl->diameter) == 0)
		return (0);
	if (parse_double_token(cursor, &cyl->height) == 0)
		return (0);
	if (cyl->diameter <= 0.0 || cyl->height <= 0.0)
		return (0);
	return (1);
}

int	parse_cylinder_line(char **cursor, t_scene *scene)
{
	t_object	*object;

	object = malloc(sizeof(*object));
	if (object == NULL)
		return (0);
	object->type = OBJ_CYLINDER;
	if (read_cylinder(cursor, &object->data.cylinder) == 0)
		return (free(object), 0);
	if (parse_color_token(cursor, &object->data.cylinder.color) == 0)
		return (free(object), 0);
	return (scene_add_object(scene, object));
}
