/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   hit.c                                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ynabti <ynabti@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/06/19 14:12:41 by ynabti            #+#    #+#             */
/*   Updated: 2026/12/01 10:00:00 by ynabti           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "miniRT.h"

int	hit_object(t_object *obj, t_ray ray, double *t)
{
	if (obj->type == SPHERE)
		return (hit_sphere(obj, ray, t));
	if (obj->type == PLANE)
		return (hit_plane(obj, ray, t));
	return (hit_cylinder(obj, ray, t));
}

static t_vec3	object_normal(t_object *obj, t_vec3 point)
{
	if (obj->type == SPHERE)
		return (vec3_normalize(vec3_sub(point, obj->pos)));
	if (obj->type == PLANE)
		return (obj->dir);
	return (cylinder_normal(obj, point));
}

int	closest_hit(t_scene *scene, t_ray ray, t_hit *hit)
{
	t_object	*obj;
	t_object	*closest;
	double		t;

	closest = NULL;
	obj = scene->objects;
	while (obj)
	{
		if (hit_object(obj, ray, &t) && (closest == NULL || t < hit->t))
		{
			closest = obj;
			hit->t = t;
		}
		obj = obj->next;
	}
	if (closest == NULL)
		return (0);
	hit->point = ray_at(ray, hit->t);
	hit->normal = object_normal(closest, hit->point);
	if (vec3_dot(hit->normal, ray.direction) > 0.0)
		hit->normal = vec3_scale(-1.0, hit->normal);
	hit->color = closest->color;
	return (1);
}
