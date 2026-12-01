/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   render.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ynabti <ynabti@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/08/02 10:33:21 by ynabti            #+#    #+#             */
/*   Updated: 2026/12/01 10:00:00 by ynabti           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "miniRT.h"

static void	put_pixel(t_app *app, int x, int y, int color)
{
	char	*dst;

	dst = app->addr + y * app->line_len + x * (app->bpp / 8);
	*(unsigned int *)dst = color;
}

static int	pixel_color(t_scene *scene, int x, int y)
{
	t_ray	ray;
	t_hit	hit;

	ray = camera_ray(&scene->camera, x, y);
	if (closest_hit(scene, ray, &hit))
		return (color_to_int(shade(scene, hit)));
	return (0);
}

void	render(t_app *app)
{
	int	x;
	int	y;

	camera_setup(&app->scene.camera);
	y = 0;
	while (y < HEIGHT)
	{
		x = 0;
		while (x < WIDTH)
		{
			put_pixel(app, x, y, pixel_color(&app->scene, x, y));
			x++;
		}
		y++;
	}
}
