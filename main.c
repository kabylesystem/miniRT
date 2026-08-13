/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ynabti <ynabti@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/08/04 09:15:42 by ynabti            #+#    #+#             */
/*   Updated: 2026/08/12 17:56:11 by ynabti           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "miniRT.h"

static void	init_app(t_app *app)
{
	app->mlx = NULL;
	app->win = NULL;
	app->img.ptr = NULL;
	scene_init(&app->scene);
}

static int	setup_window(t_app *app)
{
	app->mlx = mlx_init();
	if (!app->mlx)
		return (0);
	app->win = mlx_new_window(app->mlx, WIN_W, WIN_H, "miniRT");
	if (!app->win)
		return (0);
	app->img.ptr = mlx_new_image(app->mlx, WIN_W, WIN_H);
	if (!app->img.ptr)
		return (0);
	app->img.addr = mlx_get_data_addr(app->img.ptr, &app->img.bpp,
			&app->img.line_len, &app->img.endian);
	return (1);
}

int	main(int argc, char **argv)
{
	t_app	app;

	if (argc != 2)
		return (error_exit("usage: ./miniRT scene.rt"));
	init_app(&app);
	if (!parse_scene_file(argv[1], &app.scene))
		return (error_exit("invalid scene file"));
	if (!setup_window(&app))
		return (scene_free(&app.scene), error_exit("mlx init failed"));
	render(&app);
	mlx_hook(app.win, 2, 1L << 0, on_key, &app);
	mlx_hook(app.win, 17, 1L << 17, on_close, &app);
	mlx_hook(app.win, 12, 1L << 15, on_expose, &app);
	mlx_loop(app.mlx);
	return (0);
}
