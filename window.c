/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   window.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ynabti <ynabti@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/01 10:00:00 by ynabti            #+#    #+#             */
/*   Updated: 2026/12/01 10:00:00 by ynabti           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "miniRT.h"

void	free_app(t_app *app)
{
	if (app->img)
		mlx_destroy_image(app->mlx, app->img);
	if (app->win)
		mlx_destroy_window(app->mlx, app->win);
	if (app->mlx)
	{
		mlx_destroy_display(app->mlx);
		free(app->mlx);
	}
	scene_free(&app->scene);
}

int	close_app(t_app *app)
{
	free_app(app);
	exit(0);
	return (0);
}

static int	on_key(int key, t_app *app)
{
	if (key == KEY_ESC)
		close_app(app);
	return (0);
}

static int	on_expose(t_app *app)
{
	mlx_put_image_to_window(app->mlx, app->win, app->img, 0, 0);
	return (0);
}

void	install_hooks(t_app *app)
{
	mlx_hook(app->win, 2, 1L << 0, on_key, app);
	mlx_hook(app->win, 17, 1L << 17, close_app, app);
	mlx_hook(app->win, 12, 1L << 15, on_expose, app);
}
