/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   camera.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ynabti <ynabti@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/06/24 11:58:36 by ynabti            #+#    #+#             */
/*   Updated: 2026/12/01 10:00:00 by ynabti           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "miniRT.h"

void	camera_setup(t_camera *cam)
{
	t_vec3	world_up;

	world_up = vec3_new(0, 1, 0);
	if (fabs(cam->orientation.y) > 0.999)
		world_up = vec3_new(0, 0, 1);
	cam->right = vec3_normalize(vec3_cross(world_up, cam->orientation));
	cam->up = vec3_cross(cam->orientation, cam->right);
	cam->half_w = tan(cam->fov * M_PI / 360.0);
	cam->half_h = cam->half_w * HEIGHT / WIDTH;
}

t_ray	camera_ray(t_camera *cam, int px, int py)
{
	t_ray	ray;
	double	u;
	double	v;

	u = (2.0 * (px + 0.5) / WIDTH - 1.0) * cam->half_w;
	v = (1.0 - 2.0 * (py + 0.5) / HEIGHT) * cam->half_h;
	ray.origin = cam->position;
	ray.direction = vec3_add(cam->orientation,
			vec3_add(vec3_scale(u, cam->right), vec3_scale(v, cam->up)));
	ray.direction = vec3_normalize(ray.direction);
	return (ray);
}
