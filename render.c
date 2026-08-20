/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   render.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ynabti <ynabti@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/08/02 10:33:21 by ynabti            #+#    #+#             */
/*   Updated: 2026/08/12 15:44:57 by ynabti           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "miniRT.h"

void	put_pixel(t_img *img, int x, int y, int color)
{
	char	*dst;

	if (x < 0 || y < 0 || x >= img->w || y >= img->h)
		return ;
	dst = img->addr + (y * img->line_len + x * (img->bpp / 8));
	*(unsigned int *)dst = (unsigned int)color;
}

static int	sky_color(t_ray ray)
{
	t_color	c;
	double	t;

	t = 0.5 * (ray.direction.y + 1.0);
	c.r = (int)(12.0 + 28.0 * t);
	c.g = (int)(12.0 + 38.0 * t);
	c.b = (int)(22.0 + 68.0 * t);
	return (color_to_int(c));
}

static int	pixel_color(t_scene *scene, t_ray ray)
{
	t_hit	hit;

	if (closest_hit(scene, ray, &hit))
		return (color_to_int(shade(scene, hit)));
	return (sky_color(ray));
}

void	render_row(t_app *app, int y)
{
	int		x;
	int		s;
	int		color;
	t_ray	ray;

	s = app->img.scale;
	x = 0;
	while (x < app->img.w)
	{
		ray = camera_ray(app->scene.camera, x + s / 2, y + s / 2);
		color = pixel_color(&app->scene, ray);
		if (s == 1)
			put_pixel(&app->img, x, y, color);
		else
			app->img.low[(y / s) * app->img.lw + x / s] = color;
		x += s;
	}
}

int	render_pass(t_app *app)
{
	int	end;
	int	s;

	s = app->scale;
	app->img.scale = s;
	app->img.lw = (app->img.w + s - 1) / s;
	app->img.lh = (app->img.h + s - 1) / s;
	end = app->row + s * (app->budget * s / app->img.w + 1);
	if (end > app->img.h)
		end = app->img.h;
	run_rows(app, make_job(app->row, end, s, render_row));
	app->row = end;
	if (end < app->img.h)
		return (0);
	if (s > 1)
		upscale(app);
	app->row = 0;
	app->scale /= 2;
	return (1);
}
