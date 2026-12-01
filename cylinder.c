/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   cylinder.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ynabti <ynabti@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/07/21 14:36:28 by ynabti            #+#    #+#             */
/*   Updated: 2026/12/01 10:00:00 by ynabti           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "miniRT.h"

static double	cyl_body(t_object *cy, t_ray ray)
{
	t_vec3	oc;
	double	k[3];
	double	disc;
	double	t[2];

	oc = vec3_sub(ray.origin, cy->pos);
	k[0] = 1.0 - pow(vec3_dot(ray.direction, cy->dir), 2);
	k[1] = 2.0 * (vec3_dot(ray.direction, oc)
			- vec3_dot(ray.direction, cy->dir) * vec3_dot(oc, cy->dir));
	k[2] = vec3_dot(oc, oc) - pow(vec3_dot(oc, cy->dir), 2)
		- pow(cy->diameter / 2.0, 2);
	disc = k[1] * k[1] - 4.0 * k[0] * k[2];
	if (disc < 0.0 || k[0] < EPSILON)
		return (-1.0);
	t[0] = cyl_body_t(cy, ray, (-k[1] - sqrt(disc)) / (2.0 * k[0]));
	t[1] = cyl_body_t(cy, ray, (-k[1] + sqrt(disc)) / (2.0 * k[0]));
	return (closest_t(t[0], t[1]));
}

static double	cyl_caps(t_object *cy, t_ray ray)
{
	t_vec3	top;
	t_vec3	bottom;
	double	t_top;
	double	t_bottom;

	top = vec3_add(cy->pos, vec3_scale(cy->height / 2.0, cy->dir));
	bottom = vec3_sub(cy->pos, vec3_scale(cy->height / 2.0, cy->dir));
	t_top = cyl_cap_t(top, cy->dir, ray, cy->diameter / 2.0);
	t_bottom = cyl_cap_t(bottom, cy->dir, ray, cy->diameter / 2.0);
	return (closest_t(t_top, t_bottom));
}

int	hit_cylinder(t_object *cy, t_ray ray, double *t)
{
	*t = closest_t(cyl_body(cy, ray), cyl_caps(cy, ray));
	return (*t > 0.0);
}

t_vec3	cylinder_normal(t_object *cy, t_vec3 point)
{
	double	m;
	t_vec3	axis_point;

	m = vec3_dot(vec3_sub(point, cy->pos), cy->dir);
	if (m >= cy->height / 2.0 - EPSILON)
		return (cy->dir);
	if (m <= -cy->height / 2.0 + EPSILON)
		return (vec3_scale(-1.0, cy->dir));
	axis_point = vec3_add(cy->pos, vec3_scale(m, cy->dir));
	return (vec3_normalize(vec3_sub(point, axis_point)));
}
