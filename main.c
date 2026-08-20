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

int	error_exit(const char *msg)
{
	int	i;

	write(2, "Error\n", 6);
	i = 0;
	while (msg && msg[i])
		i++;
	if (i > 0)
		write(2, msg, i);
	write(2, "\n", 1);
	return (1);
}

static void	init_app(t_app *app)
{
	int	i;

	app->mlx = NULL;
	app->win = NULL;
	app->img.ptr = NULL;
	app->img.low = NULL;
	app->img.rows = NULL;
	app->dirty = 0;
	app->scale = 0;
	app->row = 0;
	game_defaults(&app->game);
	app->budget = 70000;
	app->menu = 0;
	i = 0;
	while (i < MENU_ROWS)
		app->setting[i++] = 1;
	i = 0;
	while (i < ACT_COUNT)
		app->held[i++] = 0;
	scene_init(&app->scene);
}

static int	setup_window(t_app *app)
{
	app->mlx = mlx_init();
	if (!app->mlx)
		return (0);
	mlx_get_screen_size(app->mlx, &app->screen_w, &app->screen_h);
	return (create_window(app, 0.66));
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
	app.scale = app.move_scale;
	app.dirty = 1;
	mlx_loop_hook(app.mlx, on_loop, &app);
	mlx_loop(app.mlx);
	return (0);
}
