/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   render.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: naly <naly@student.42.fr>                  +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/08/13 10:00:00 by naly              #+#    #+#             */
/*   Updated: 2026/08/13 10:00:00 by naly             ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "miniRT.h"

static void	put_pixel(t_img *img, int x, int y, int color)
{
	char	*dst;

	dst = img->addr + (y * img->line_len + x * (img->bpp / 8));
	*(unsigned int *)dst = (unsigned int)color;
}

static int	pixel_color(t_scene *scene, t_ray ray)
{
	t_hit	hit;

	if (closest_hit(scene, ray, &hit))
		return (color_to_int(shade(scene, hit)));
	return (0x101018);
}

void	render(t_app *app)
{
	int		x;
	int		y;
	t_ray	ray;

	y = 0;
	while (y < WIN_H)
	{
		x = 0;
		while (x < WIN_W)
		{
			ray = camera_ray(app->scene.camera, x, y);
			put_pixel(&app->img, x, y, pixel_color(&app->scene, ray));
			x++;
		}
		y++;
	}
	mlx_put_image_to_window(app->mlx, app->win, app->img.ptr, 0, 0);
}
