/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   plane.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: naly <naly@student.42.fr>                  +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/08/13 10:00:00 by naly              #+#    #+#             */
/*   Updated: 2026/08/13 10:00:00 by naly             ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "miniRT.h"

int	hit_plane(t_plane plane, t_ray ray, double *t)
{
	double	denom;
	double	dist;

	denom = vec3_dot(ray.direction, plane.normal);
	if (fabs(denom) < EPSILON)
		return (0);
	dist = vec3_dot(vec3_sub(plane.point, ray.origin), plane.normal) / denom;
	if (dist <= EPSILON)
		return (0);
	*t = dist;
	return (1);
}
