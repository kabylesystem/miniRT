/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   camera.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: naly <naly@student.42.fr>                  +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/08/13 10:00:00 by naly              #+#    #+#             */
/*   Updated: 2026/08/13 10:00:00 by naly             ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "miniRT.h"

static t_vec3	pick_right(t_vec3 forward)
{
	t_vec3	up;

	up = vec3_new(0, 1, 0);
	if (fabs(forward.y) > 0.999)
		up = vec3_new(0, 0, 1);
	return (vec3_normalize(vec3_cross(up, forward)));
}

t_ray	camera_ray(t_camera cam, int px, int py)
{
	t_ray	ray;
	t_vec3	right;
	t_vec3	up;
	double	s[2];

	right = pick_right(cam.orientation);
	up = vec3_cross(cam.orientation, right);
	s[0] = tan(cam.fov * acos(-1.0) / 360.0);
	s[1] = s[0] * (double)WIN_H / (double)WIN_W;
	s[0] = (2.0 * (px + 0.5) / WIN_W - 1.0) * s[0];
	s[1] = (1.0 - 2.0 * (py + 0.5) / WIN_H) * s[1];
	ray.origin = cam.position;
	ray.direction = vec3_add(cam.orientation,
			vec3_add(vec3_scale(s[0], right), vec3_scale(s[1], up)));
	ray.direction = vec3_normalize(ray.direction);
	return (ray);
}
