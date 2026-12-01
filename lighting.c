/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   lighting.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ynabti <ynabti@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/06/19 14:12:41 by ynabti            #+#    #+#             */
/*   Updated: 2026/12/01 10:00:00 by ynabti           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "miniRT.h"

static int	in_shadow(t_scene *scene, t_hit hit)
{
	t_ray		ray;
	t_vec3		to_light;
	t_object	*obj;
	double		dist;
	double		t;

	to_light = vec3_sub(scene->light.position, hit.point);
	dist = vec3_length(to_light);
	ray.origin = vec3_add(hit.point, vec3_scale(SHADOW_BIAS, hit.normal));
	ray.direction = vec3_normalize(to_light);
	obj = scene->objects;
	while (obj)
	{
		if (hit_object(obj, ray, &t) && t < dist)
			return (1);
		obj = obj->next;
	}
	return (0);
}

static int	channel(int object, int ambient, double ratio, double diffuse)
{
	double	value;

	value = object * (ambient / 255.0 * ratio + diffuse);
	if (value > 255.0)
		return (255);
	return ((int)value);
}

t_color	shade(t_scene *scene, t_hit hit)
{
	t_ambient	a;
	t_vec3		to_light;
	double		diffuse;
	t_color		res;

	a = scene->ambient;
	diffuse = 0.0;
	if (scene->has_light && !in_shadow(scene, hit))
	{
		to_light = vec3_normalize(vec3_sub(scene->light.position, hit.point));
		diffuse = vec3_dot(hit.normal, to_light) * scene->light.brightness;
		if (diffuse < 0.0)
			diffuse = 0.0;
	}
	res.r = channel(hit.color.r, a.color.r, a.ratio, diffuse);
	res.g = channel(hit.color.g, a.color.g, a.ratio, diffuse);
	res.b = channel(hit.color.b, a.color.b, a.ratio, diffuse);
	return (res);
}

int	color_to_int(t_color c)
{
	return ((c.r << 16) | (c.g << 8) | c.b);
}
