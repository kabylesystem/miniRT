/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   window.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ynabti <ynabti@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/06/19 14:12:41 by ynabti            #+#    #+#             */
/*   Updated: 2026/08/12 18:47:03 by ynabti           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "miniRT.h"

int	on_expose(t_app *app)
{
	draw_frame(app);
	return (0);
}

void	install_hooks(t_app *app)
{
	mlx_hook(app->win, 2, 1L << 0, on_key, app);
	mlx_hook(app->win, 3, 1L << 1, on_key_release, app);
	mlx_hook(app->win, 4, 1L << 2, on_mouse_press, app);
	mlx_hook(app->win, 6, 1L << 6, on_mouse_move, app);
	mlx_hook(app->win, 17, 1L << 17, on_close, app);
	mlx_hook(app->win, 12, 1L << 15, on_expose, app);
}

static void	pick_size(t_app *app, double frac)
{
	app->img.w = (int)(app->screen_w * frac);
	app->img.h = (int)(app->screen_h * frac);
	if (frac >= 0.99)
	{
		app->img.w = app->screen_w;
		app->img.h = app->screen_h - app->screen_h / 16;
	}
	if (app->img.w < MIN_W || app->img.h < MIN_H)
	{
		app->img.w = MIN_W;
		app->img.h = MIN_H;
	}
	app->scene.camera.width = app->img.w;
	app->scene.camera.height = app->img.h;
	camera_setup(&app->scene.camera);
	compute_scale(app);
}

int	create_window(t_app *app, double frac)
{
	pick_size(app, frac);
	app->win = mlx_new_window(app->mlx, app->img.w, app->img.h, "miniRT");
	if (!app->win)
		return (0);
	app->img.ptr = mlx_new_image(app->mlx, app->img.w, app->img.h);
	app->img.low = malloc(sizeof(int) * app->img.w * app->img.h);
	app->img.rows = malloc(sizeof(int) * app->img.w * app->img.h);
	if (!app->img.ptr || !app->img.low || !app->img.rows)
		return (0);
	app->img.addr = mlx_get_data_addr(app->img.ptr, &app->img.bpp,
			&app->img.line_len, &app->img.endian);
	install_hooks(app);
	return (1);
}

int	resize_window(t_app *app, double frac)
{
	mlx_destroy_image(app->mlx, app->img.ptr);
	mlx_destroy_window(app->mlx, app->win);
	free(app->img.low);
	free(app->img.rows);
	app->img.ptr = NULL;
	app->win = NULL;
	app->img.low = NULL;
	app->img.rows = NULL;
	if (!create_window(app, frac))
		return (0);
	app->dirty = 1;
	return (1);
}
