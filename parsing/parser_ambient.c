/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parser_ambient.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ynabti <ynabti@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/07/10 13:28:06 by ynabti            #+#    #+#             */
/*   Updated: 2026/08/12 14:21:17 by ynabti           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "miniRT.h"

int	parse_ambient_line(char **cursor, t_scene *scene)
{
	if (scene->has_ambient != 0)
		return (0);
	if (parse_double_token(cursor, &scene->ambient.ratio) == 0)
		return (0);
	if (scene->ambient.ratio < 0.0 || scene->ambient.ratio > 1.0)
		return (0);
	if (parse_color_token(cursor, &scene->ambient.color) == 0)
		return (0);
	scene->has_ambient = 1;
	return (1);
}

int	parse_camera_line(char **cursor, t_scene *scene)
{
	if (scene->has_camera != 0)
		return (0);
	if (parse_vec3_token(cursor, &scene->camera.position) == 0)
		return (0);
	if (parse_vec3_token(cursor, &scene->camera.orientation) == 0)
		return (0);
	scene->camera.orientation = vec3_normalize(scene->camera.orientation);
	if (vec3_length(scene->camera.orientation) == 0.0)
		return (0);
	if (parse_double_token(cursor, &scene->camera.fov) == 0)
		return (0);
	if (scene->camera.fov <= 0.0 || scene->camera.fov >= 180.0)
		return (0);
	scene->has_camera = 1;
	return (1);
}

int	parse_light_line(char **cursor, t_scene *scene)
{
	t_light	*light;

	if (!BONUS && scene->light_count != 0)
		return (0);
	light = malloc(sizeof(*light));
	if (light == NULL)
		return (0);
	if (parse_vec3_token(cursor, &light->position) == 0)
		return (free(light), 0);
	if (parse_double_token(cursor, &light->brightness) == 0)
		return (free(light), 0);
	if (light->brightness < 0.0 || light->brightness > 1.0)
		return (free(light), 0);
	if (parse_color_token(cursor, &light->color) == 0)
		return (free(light), 0);
	return (scene_add_light(scene, light));
}
