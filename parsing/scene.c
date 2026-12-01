/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   scene.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ynabti <ynabti@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/07/12 10:44:23 by ynabti            #+#    #+#             */
/*   Updated: 2026/12/01 10:00:00 by ynabti           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "miniRT.h"

void	scene_init(t_scene *scene)
{
	scene->has_ambient = 0;
	scene->has_camera = 0;
	scene->has_light = 0;
	scene->objects = NULL;
}

t_object	*add_object(t_scene *scene, t_type type)
{
	t_object	*obj;

	obj = malloc(sizeof(t_object));
	if (obj == NULL)
		return (NULL);
	obj->type = type;
	obj->dir = vec3_new(0, 0, 0);
	obj->diameter = 0.0;
	obj->height = 0.0;
	obj->next = scene->objects;
	scene->objects = obj;
	return (obj);
}

void	scene_free(t_scene *scene)
{
	t_object	*next;

	while (scene->objects)
	{
		next = scene->objects->next;
		free(scene->objects);
		scene->objects = next;
	}
}
