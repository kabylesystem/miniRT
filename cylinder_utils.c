/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   cylinder_utils.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ynabti <ynabti@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/07/21 15:02:11 by ynabti            #+#    #+#             */
/*   Updated: 2026/08/11 19:55:39 by ynabti           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "miniRT.h"

double	cyl_valid_body_t(t_cylinder c, t_ray ray, double t, double h)
{
	double	m;

	if (t <= EPSILON)
		return (-1.0);
	m = vec3_dot(vec3_sub(ray_at(ray, t), c.center), c.axis);
	if (m < -h || m > h)
		return (-1.0);
	return (t);
}

double	cyl_cap_t(t_vec3 center, t_vec3 axis, t_ray ray, double r)
{
	double	denom;
	double	t;

	denom = vec3_dot(ray.direction, axis);
	if (fabs(denom) < EPSILON)
		return (-1.0);
	t = vec3_dot(vec3_sub(center, ray.origin), axis) / denom;
	if (t <= EPSILON)
		return (-1.0);
	if (vec3_dot(vec3_sub(ray_at(ray, t), center),
			vec3_sub(ray_at(ray, t), center)) > r * r)
		return (-1.0);
	return (t);
}
