/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   sphere.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ynabti <ynabti@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/06/27 16:44:15 by ynabti            #+#    #+#             */
/*   Updated: 2026/08/10 14:52:26 by ynabti           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "miniRT.h"

int	hit_sphere(t_sphere sphere, t_ray ray, double *t)
{
	t_vec3	oc;
	double	k[3];
	double	disc;
	double	root;

	oc = vec3_sub(ray.origin, sphere.center);
	k[0] = vec3_dot(ray.direction, ray.direction);
	k[1] = 2.0 * vec3_dot(oc, ray.direction);
	k[2] = vec3_dot(oc, oc) - (sphere.diameter / 2.0) * (sphere.diameter / 2.0);
	disc = k[1] * k[1] - 4.0 * k[0] * k[2];
	if (disc < 0.0)
		return (0);
	root = (-k[1] - sqrt(disc)) / (2.0 * k[0]);
	if (root <= EPSILON)
		root = (-k[1] + sqrt(disc)) / (2.0 * k[0]);
	if (root <= EPSILON)
		return (0);
	*t = root;
	return (1);
}

t_vec3	sphere_normal(t_sphere sphere, t_vec3 point)
{
	return (vec3_normalize(vec3_sub(point, sphere.center)));
}
