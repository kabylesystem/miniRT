/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   sphere.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ynabti <ynabti@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/06/27 16:44:15 by ynabti            #+#    #+#             */
/*   Updated: 2026/12/01 10:00:00 by ynabti           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "miniRT.h"

int	hit_sphere(t_object *sp, t_ray ray, double *t)
{
	t_vec3	oc;
	double	b;
	double	c;
	double	disc;

	oc = vec3_sub(ray.origin, sp->pos);
	b = 2.0 * vec3_dot(oc, ray.direction);
	c = vec3_dot(oc, oc) - (sp->diameter / 2.0) * (sp->diameter / 2.0);
	disc = b * b - 4.0 * c;
	if (disc < 0.0)
		return (0);
	*t = (-b - sqrt(disc)) / 2.0;
	if (*t <= EPSILON)
		*t = (-b + sqrt(disc)) / 2.0;
	return (*t > EPSILON);
}
