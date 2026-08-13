/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   lighting.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ynabti <ynabti@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/07/29 13:21:34 by ynabti            #+#    #+#             */
/*   Updated: 2026/08/12 11:38:02 by ynabti           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "miniRT.h"

int	in_shadow(t_scene *scene, t_hit hit, t_light *light)
{
	t_ray	sray;
	t_hit	sh;
	double	dist;
	t_vec3	ldir;

	ldir = vec3_sub(light->position, hit.point);
	dist = vec3_length(ldir);
	sray.direction = vec3_normalize(ldir);
	sray.origin = vec3_add(hit.point, vec3_scale(0.0001, hit.normal));
	if (closest_hit(scene, sray, &sh) && sh.t < dist)
		return (1);
	return (0);
}

static double	diffuse_sum(t_scene *scene, t_hit hit)
{
	t_light	*light;
	double	sum;
	t_vec3	ldir;
	double	d;

	sum = 0.0;
	light = scene->lights;
	while (light)
	{
		if (!in_shadow(scene, hit, light))
		{
			ldir = vec3_normalize(vec3_sub(light->position, hit.point));
			d = vec3_dot(hit.normal, ldir);
			if (d > 0.0)
				sum += d * light->brightness;
		}
		light = light->next;
	}
	return (sum);
}

static int	channel(int base, int amb_c, double amb, double diff)
{
	double	v;

	v = base * (amb * amb_c / 255.0 + diff);
	if (v > 255.0)
		return (255);
	return ((int)v);
}

t_color	shade(t_scene *scene, t_hit hit)
{
	t_color	res;
	double	amb;
	double	diff;

	amb = scene->ambient.ratio;
	diff = diffuse_sum(scene, hit);
	res.r = channel(hit.color.r, scene->ambient.color.r, amb, diff);
	res.g = channel(hit.color.g, scene->ambient.color.g, amb, diff);
	res.b = channel(hit.color.b, scene->ambient.color.b, amb, diff);
	return (res);
}
