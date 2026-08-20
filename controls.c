/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   controls.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ynabti <ynabti@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/06/19 14:12:41 by ynabti            #+#    #+#             */
/*   Updated: 2026/08/12 18:47:03 by ynabti           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "miniRT.h"

static t_vec3	rotate_around(t_vec3 v, t_vec3 k, double a)
{
	t_vec3	res;

	res = vec3_scale(cos(a), v);
	res = vec3_add(res, vec3_scale(sin(a), vec3_cross(k, v)));
	res = vec3_add(res, vec3_scale(vec3_dot(k, v) * (1.0 - cos(a)), k));
	return (vec3_normalize(res));
}

void	camera_turn(t_camera *cam, double yaw, double pitch)
{
	t_vec3	dir;
	t_vec3	tilted;

	dir = cam->orientation;
	if (yaw != 0.0)
		dir = rotate_around(dir, vec3_new(0, 1, 0), yaw);
	if (pitch != 0.0)
	{
		tilted = rotate_around(dir, camera_right(dir), pitch);
		if (fabs(tilted.y) < 0.99)
			dir = tilted;
	}
	cam->orientation = dir;
	camera_setup(cam);
}

static void	apply_move(t_camera *cam, int *held)
{
	t_vec3	right;
	t_vec3	step;

	right = camera_right(cam->orientation);
	step = vec3_new(0, 0, 0);
	if (held[ACT_FWD])
		step = vec3_add(step, cam->orientation);
	if (held[ACT_BACK])
		step = vec3_sub(step, cam->orientation);
	if (held[ACT_RIGHT])
		step = vec3_add(step, right);
	if (held[ACT_LEFT])
		step = vec3_sub(step, right);
	if (held[ACT_UP])
		step.y += 1.0;
	if (held[ACT_DOWN])
		step.y -= 1.0;
	if (vec3_length(step) > 0.0)
		cam->position = vec3_add(cam->position,
				vec3_scale(MOVE_STEP, vec3_normalize(step)));
}

static void	apply_turn(t_camera *cam, int *held)
{
	double	yaw;
	double	pitch;

	yaw = (held[ACT_TURN_R] - held[ACT_TURN_L]) * TURN_STEP;
	pitch = (held[ACT_TURN_D] - held[ACT_TURN_U]) * TURN_STEP;
	camera_turn(cam, yaw, pitch);
}

int	update_camera(t_app *app)
{
	int	i;
	int	any;

	any = 0;
	i = 0;
	while (i < ACT_COUNT)
	{
		if (app->held[i])
			any = 1;
		i++;
	}
	if (!any)
		return (0);
	apply_move(&app->scene.camera, app->held);
	apply_turn(&app->scene.camera, app->held);
	return (1);
}
