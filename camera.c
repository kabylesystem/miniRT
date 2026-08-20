/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   camera.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ynabti <ynabti@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/06/24 11:58:36 by ynabti            #+#    #+#             */
/*   Updated: 2026/08/11 21:33:47 by ynabti           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "miniRT.h"

t_vec3	camera_right(t_vec3 forward)
{
	t_vec3	up;

	up = vec3_new(0, 1, 0);
	if (fabs(forward.y) > 0.999)
		up = vec3_new(0, 0, 1);
	return (vec3_normalize(vec3_cross(up, forward)));
}

void	camera_setup(t_camera *cam)
{
	cam->right = camera_right(cam->orientation);
	cam->up = vec3_cross(cam->orientation, cam->right);
	cam->half_w = tan(cam->fov * acos(-1.0) / 360.0);
	cam->half_h = cam->half_w * (double)cam->height / (double)cam->width;
}

t_ray	camera_ray(t_camera cam, int px, int py)
{
	t_ray	ray;
	double	u;
	double	v;

	u = (2.0 * (px + 0.5) / cam.width - 1.0) * cam.half_w;
	v = (1.0 - 2.0 * (py + 0.5) / cam.height) * cam.half_h;
	ray.origin = cam.position;
	ray.direction = vec3_add(cam.orientation,
			vec3_add(vec3_scale(u, cam.right), vec3_scale(v, cam.up)));
	ray.direction = vec3_normalize(ray.direction);
	return (ray);
}
