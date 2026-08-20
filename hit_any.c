/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   hit_any.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ynabti <ynabti@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/06/19 14:12:41 by ynabti            #+#    #+#             */
/*   Updated: 2026/08/12 18:47:03 by ynabti           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "miniRT.h"

int	hit_object(t_object *obj, t_ray ray, double *t)
{
	if (obj->type == OBJ_SPHERE)
		return (hit_sphere(obj->data.sphere, ray, t));
	if (obj->type == OBJ_PLANE)
		return (hit_plane(obj->data.plane, ray, t));
	return (hit_cylinder(obj->data.cylinder, ray, t));
}

static int	any_in_parts(t_monster *m, t_ray ray, double max_t)
{
	int			p;
	double		t;
	t_sphere	bound;

	if (!m->alive)
		return (0);
	bound.center = m->pos;
	bound.diameter = 2.0 * MONSTER_RADIUS * m->size;
	if (!hit_sphere(bound, ray, &t))
		return (0);
	p = 0;
	while (p < PART_COUNT)
	{
		if (hit_object(&m->parts[p], ray, &t) && t < max_t)
			return (1);
		p++;
	}
	return (0);
}

int	any_hit(t_scene *scene, t_ray ray, double max_t)
{
	t_object	*obj;
	double		t;
	int			i;

	obj = scene->objects;
	while (obj)
	{
		if (hit_object(obj, ray, &t) && t < max_t)
			return (1);
		obj = obj->next;
	}
	i = 0;
	while (i < scene->monster_count)
	{
		if (any_in_parts(&scene->monsters[i], ray, max_t))
			return (1);
		i++;
	}
	return (0);
}
