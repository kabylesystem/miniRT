/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   lighting.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ynabti <ynabti@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/06/19 14:12:41 by ynabti            #+#    #+#             */
/*   Updated: 2026/08/12 18:47:03 by ynabti           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "miniRT.h"

int	in_shadow(t_scene *scene, t_hit hit, t_light *light)
{
	t_ray	sray;
	double	dist;
	t_vec3	ldir;

	ldir = vec3_sub(light->position, hit.point);
	dist = vec3_length(ldir);
	sray.direction = vec3_normalize(ldir);
	sray.origin = vec3_add(hit.point, vec3_scale(0.0001, hit.normal));
	return (any_hit(scene, sray, dist));
}

static t_vec3	light_rgb(t_light *light)
{
	if (!BONUS)
		return (vec3_new(light->brightness, light->brightness,
				light->brightness));
	return (vec3_scale(light->brightness / 255.0, vec3_new(light->color.r,
				light->color.g, light->color.b)));
}

static void	add_light(t_scene *scene, t_hit hit, t_light *light, t_vec3 *acc)
{
	t_vec3	ldir;
	t_vec3	rgb;
	double	d;

	if (in_shadow(scene, hit, light))
		return ;
	ldir = vec3_normalize(vec3_sub(light->position, hit.point));
	rgb = light_rgb(light);
	d = vec3_dot(hit.normal, ldir);
	if (d > 0.0)
		acc[0] = vec3_add(acc[0], vec3_scale(d, rgb));
	if (BONUS)
		acc[1] = vec3_add(acc[1], vec3_scale(specular_term(hit, ldir,
						scene->camera.position), rgb));
}

static int	channel(double base, double amb, double diff, double spec)
{
	double	v;

	v = base * (amb + diff) + 255.0 * spec;
	if (v > 255.0)
		return (255);
	return ((int)v);
}

t_color	shade(t_scene *scene, t_hit hit)
{
	t_color	res;
	t_vec3	amb;
	t_vec3	acc[2];
	t_light	*light;

	amb = vec3_scale(scene->ambient.ratio / 255.0, vec3_new(
				scene->ambient.color.r, scene->ambient.color.g,
				scene->ambient.color.b));
	acc[0] = vec3_new(0, 0, 0);
	acc[1] = vec3_new(0, 0, 0);
	light = scene->lights;
	while (light)
	{
		add_light(scene, hit, light, acc);
		light = light->next;
	}
	res.r = channel(hit.color.r, amb.x, acc[0].x, acc[1].x);
	res.g = channel(hit.color.g, amb.y, acc[0].y, acc[1].y);
	res.b = channel(hit.color.b, amb.z, acc[0].z, acc[1].z);
	return (res);
}
