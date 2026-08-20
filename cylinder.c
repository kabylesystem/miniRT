/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   cylinder.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ynabti <ynabti@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/07/21 14:36:28 by ynabti            #+#    #+#             */
/*   Updated: 2026/08/11 19:41:07 by ynabti           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "miniRT.h"

static double	cyl_body(t_cylinder c, t_ray ray, double r, double h)
{
	t_vec3	dp;
	double	k[3];
	double	disc;
	double	t[2];

	dp = vec3_sub(ray.origin, c.center);
	k[0] = vec3_dot(ray.direction, ray.direction)
		- vec3_dot(ray.direction, c.axis) * vec3_dot(ray.direction, c.axis);
	k[1] = 2 * (vec3_dot(ray.direction, dp)
			- vec3_dot(ray.direction, c.axis) * vec3_dot(dp, c.axis));
	k[2] = vec3_dot(dp, dp) - vec3_dot(dp, c.axis) * vec3_dot(dp, c.axis)
		- r * r;
	disc = k[1] * k[1] - 4 * k[0] * k[2];
	if (disc < 0 || k[0] < EPSILON)
		return (-1.0);
	t[0] = cyl_valid_body_t(c, ray, (-k[1] - sqrt(disc)) / (2 * k[0]), h);
	t[1] = cyl_valid_body_t(c, ray, (-k[1] + sqrt(disc)) / (2 * k[0]), h);
	if (t[0] > 0)
		return (t[0]);
	return (t[1]);
}

static double	cyl_caps(t_cylinder c, t_ray ray, double r, double h)
{
	double	t0;
	double	t1;
	t_vec3	top;
	t_vec3	bot;

	top = vec3_add(c.center, vec3_scale(h, c.axis));
	bot = vec3_sub(c.center, vec3_scale(h, c.axis));
	t0 = cyl_cap_t(top, c.axis, ray, r);
	t1 = cyl_cap_t(bot, c.axis, ray, r);
	if (t0 > 0 && (t1 < 0 || t0 < t1))
		return (t0);
	return (t1);
}

int	hit_cylinder(t_cylinder cyl, t_ray ray, double *t)
{
	double	r;
	double	h;
	double	tb;
	double	tc;

	r = cyl.diameter / 2.0;
	h = cyl.height / 2.0;
	tb = cyl_body(cyl, ray, r, h);
	tc = cyl_caps(cyl, ray, r, h);
	if (tb > 0 && (tc < 0 || tb < tc))
		*t = tb;
	else
		*t = tc;
	if (*t <= EPSILON)
		return (0);
	return (1);
}

t_vec3	cylinder_normal(t_cylinder cyl, t_vec3 point)
{
	double	m;
	double	h;
	t_vec3	axis_point;

	h = cyl.height / 2.0;
	m = vec3_dot(vec3_sub(point, cyl.center), cyl.axis);
	if (m >= h - EPSILON)
		return (cyl.axis);
	if (m <= -h + EPSILON)
		return (vec3_scale(-1.0, cyl.axis));
	axis_point = vec3_add(cyl.center, vec3_scale(m, cyl.axis));
	return (vec3_normalize(vec3_sub(point, axis_point)));
}
