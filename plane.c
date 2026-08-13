/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   plane.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ynabti <ynabti@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/07/18 10:17:43 by ynabti            #+#    #+#             */
/*   Updated: 2026/08/10 15:08:52 by ynabti           ###   ########.fr       */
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
