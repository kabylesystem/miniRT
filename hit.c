/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   hit.c                                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ynabti <ynabti@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/06/19 14:12:41 by ynabti            #+#    #+#             */
/*   Updated: 2026/08/12 18:47:03 by ynabti           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "miniRT.h"

static void	fill_hit(t_object *obj, t_ray ray, double t, t_hit *hit)
{
	hit->t = t;
	hit->obj = obj;
	hit->point = ray_at(ray, t);
	if (obj->type == OBJ_SPHERE)
	{
		hit->normal = sphere_normal(obj->data.sphere, hit->point);
		hit->color = obj->data.sphere.color;
	}
	else if (obj->type == OBJ_PLANE)
	{
		hit->normal = obj->data.plane.normal;
		hit->color = obj->data.plane.color;
		if (BONUS)
			hit->color = checker_color(hit->point, hit->color);
	}
	else
	{
		hit->normal = cylinder_normal(obj->data.cylinder, hit->point);
		hit->color = obj->data.cylinder.color;
	}
	if (vec3_dot(hit->normal, ray.direction) > 0.0)
		hit->normal = vec3_scale(-1.0, hit->normal);
}

static int	scan_list(t_object *obj, t_ray ray, t_hit *hit, int found)
{
	double	t;

	while (obj)
	{
		if (hit_object(obj, ray, &t) && (found == 0 || t < hit->t))
		{
			found = 1;
			fill_hit(obj, ray, t, hit);
		}
		obj = obj->next;
	}
	return (found);
}

static int	scan_parts(t_monster *m, t_ray ray, t_hit *hit, int found)
{
	int			p;
	double		t;
	t_sphere	bound;

	bound.center = m->pos;
	bound.diameter = 2.0 * MONSTER_RADIUS * m->size;
	if (!m->alive || !hit_sphere(bound, ray, &t))
		return (found);
	p = 0;
	while (p < PART_COUNT)
	{
		if (hit_object(&m->parts[p], ray, &t) && (found == 0 || t < hit->t))
		{
			found = 1;
			fill_hit(&m->parts[p], ray, t, hit);
		}
		p++;
	}
	return (found);
}

static int	scan_monsters(t_scene *scene, t_ray ray, t_hit *hit, int found)
{
	int	i;

	i = 0;
	while (i < scene->monster_count)
	{
		found = scan_parts(&scene->monsters[i], ray, hit, found);
		i++;
	}
	return (found);
}

int	closest_hit(t_scene *scene, t_ray ray, t_hit *hit)
{
	int	found;

	found = scan_list(scene->objects, ray, hit, 0);
	if (scene->monster_count > 0)
		found = scan_monsters(scene, ray, hit, found);
	return (found);
}
