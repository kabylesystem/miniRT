/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   scene.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ynabti <ynabti@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/07/12 10:44:23 by ynabti            #+#    #+#             */
/*   Updated: 2026/08/06 18:11:35 by ynabti           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "miniRT.h"

void	scene_init(t_scene *scene)
{
	if (scene == NULL)
		return ;
	scene->has_ambient = 0;
	scene->has_camera = 0;
	scene->light_count = 0;
	scene->object_count = 0;
	scene->ambient.ratio = 0.0;
	scene->ambient.color.r = 0;
	scene->ambient.color.g = 0;
	scene->ambient.color.b = 0;
	scene->camera.position = vec3_new(0.0, 0.0, 0.0);
	scene->camera.orientation = vec3_new(0.0, 0.0, 0.0);
	scene->camera.fov = 0.0;
	scene->lights = NULL;
	scene->objects = NULL;
	scene->monster_count = 0;
}

int	scene_add_light(t_scene *scene, t_light *light)
{
	t_light	*cursor;

	if (scene == NULL || light == NULL)
		return (0);
	light->next = NULL;
	if (scene->lights == NULL)
		scene->lights = light;
	else
	{
		cursor = scene->lights;
		while (cursor->next != NULL)
			cursor = cursor->next;
		cursor->next = light;
	}
	scene->light_count++;
	return (1);
}

int	scene_add_object(t_scene *scene, t_object *object)
{
	t_object	*cursor;

	if (scene == NULL || object == NULL)
		return (0);
	object->next = NULL;
	if (scene->objects == NULL)
		scene->objects = object;
	else
	{
		cursor = scene->objects;
		while (cursor->next != NULL)
			cursor = cursor->next;
		cursor->next = object;
	}
	scene->object_count++;
	return (1);
}

void	scene_free(t_scene *scene)
{
	t_light		*light;
	t_light		*next_light;
	t_object	*object;
	t_object	*next_object;

	if (scene == NULL)
		return ;
	light = scene->lights;
	while (light != NULL)
	{
		next_light = light->next;
		free(light);
		light = next_light;
	}
	object = scene->objects;
	while (object != NULL)
	{
		next_object = object->next;
		free(object);
		object = next_object;
	}
	scene_init(scene);
}
