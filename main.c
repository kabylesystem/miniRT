/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ynabti <ynabti@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/08/04 09:15:42 by ynabti            #+#    #+#             */
/*   Updated: 2026/12/01 10:00:00 by ynabti           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "miniRT.h"

int	error_exit(const char *msg)
{
	write(2, "Error\n", 6);
	write(2, msg, str_len(msg));
	write(2, "\n", 1);
	return (1);
}

static int	open_window(t_app *app)
{
	app->win = NULL;
	app->img = NULL;
	app->mlx = mlx_init();
	if (app->mlx == NULL)
		return (0);
	app->win = mlx_new_window(app->mlx, WIDTH, HEIGHT, "miniRT");
	if (app->win == NULL)
		return (0);
	app->img = mlx_new_image(app->mlx, WIDTH, HEIGHT);
	if (app->img == NULL)
		return (0);
	app->addr = mlx_get_data_addr(app->img, &app->bpp, &app->line_len,
			&app->endian);
	return (1);
}

int	main(int argc, char **argv)
{
	t_app		app;
	const char	*error;

	if (argc != 2)
		return (error_exit("usage: ./miniRT <scene.rt>"));
	scene_init(&app.scene);
	error = parse_scene_file(argv[1], &app.scene);
	if (error != NULL)
	{
		scene_free(&app.scene);
		return (error_exit(error));
	}
	if (open_window(&app) == 0)
	{
		free_app(&app);
		return (error_exit("cannot open the window"));
	}
	render(&app);
	mlx_put_image_to_window(app.mlx, app.win, app.img, 0, 0);
	install_hooks(&app);
	mlx_loop(app.mlx);
	return (0);
}
