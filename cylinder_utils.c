/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   cylinder_utils.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ynabti <ynabti@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/07/21 15:02:11 by ynabti            #+#    #+#             */
/*   Updated: 2026/12/01 10:00:00 by ynabti           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "miniRT.h"

double	closest_t(double a, double b)
{
	if (a > 0.0 && (b < 0.0 || a < b))
		return (a);
	if (b > 0.0)
		return (b);
	return (-1.0);
}

double	cyl_body_t(t_object *cy, t_ray ray, double t)
{
	double	m;

	if (t <= EPSILON)
		return (-1.0);
	m = vec3_dot(vec3_sub(ray_at(ray, t), cy->pos), cy->dir);
	if (m < -cy->height / 2.0 || m > cy->height / 2.0)
		return (-1.0);
	return (t);
}

double	cyl_cap_t(t_vec3 center, t_vec3 axis, t_ray ray, double r)
{
	double	t;
	t_vec3	d;

	t = plane_t(center, axis, ray);
	if (t < 0.0)
		return (-1.0);
	d = vec3_sub(ray_at(ray, t), center);
	if (vec3_dot(d, d) > r * r)
		return (-1.0);
	return (t);
}
