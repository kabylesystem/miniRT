/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   plane.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ynabti <ynabti@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/07/18 10:17:43 by ynabti            #+#    #+#             */
/*   Updated: 2026/12/01 10:00:00 by ynabti           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "miniRT.h"

double	plane_t(t_vec3 point, t_vec3 normal, t_ray ray)
{
	double	denom;
	double	t;

	denom = vec3_dot(ray.direction, normal);
	if (fabs(denom) < EPSILON)
		return (-1.0);
	t = vec3_dot(vec3_sub(point, ray.origin), normal) / denom;
	if (t <= EPSILON)
		return (-1.0);
	return (t);
}

int	hit_plane(t_object *pl, t_ray ray, double *t)
{
	*t = plane_t(pl->pos, pl->dir, ray);
	return (*t > 0.0);
}
