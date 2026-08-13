/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   hit.c                                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: naly <naly@student.42.fr>                  +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/08/13 10:00:00 by naly              #+#    #+#             */
/*   Updated: 2026/08/13 10:00:00 by naly             ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "miniRT.h"

static int	hit_object(t_object *obj, t_ray ray, double *t)
{
	if (obj->type == OBJ_SPHERE)
		return (hit_sphere(obj->data.sphere, ray, t));
	if (obj->type == OBJ_PLANE)
		return (hit_plane(obj->data.plane, ray, t));
	return (hit_cylinder(obj->data.cylinder, ray, t));
}

static void	fill_hit(t_object *obj, t_ray ray, double t, t_hit *hit)
{
	hit->t = t;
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
	}
	else
	{
		hit->normal = cylinder_normal(obj->data.cylinder, hit->point);
		hit->color = obj->data.cylinder.color;
	}
	if (vec3_dot(hit->normal, ray.direction) > 0.0)
		hit->normal = vec3_scale(-1.0, hit->normal);
}

int	closest_hit(t_scene *scene, t_ray ray, t_hit *hit)
{
	t_object	*obj;
	double		t;
	double		best;
	int			found;

	best = 0.0;
	found = 0;
	obj = scene->objects;
	while (obj)
	{
		if (hit_object(obj, ray, &t) && (found == 0 || t < best))
		{
			best = t;
			found = 1;
			fill_hit(obj, ray, t, hit);
		}
		obj = obj->next;
	}
	return (found);
}
