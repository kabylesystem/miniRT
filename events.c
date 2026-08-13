/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   events.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: naly <naly@student.42.fr>                  +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/08/13 10:00:00 by naly              #+#    #+#             */
/*   Updated: 2026/08/13 10:00:00 by naly             ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "miniRT.h"

static void	cleanup(t_app *app)
{
	if (app->img.ptr)
		mlx_destroy_image(app->mlx, app->img.ptr);
	if (app->win)
		mlx_destroy_window(app->mlx, app->win);
	if (app->mlx)
	{
		mlx_destroy_display(app->mlx);
		free(app->mlx);
	}
	scene_free(&app->scene);
}

int	on_key(int key, t_app *app)
{
	if (key == KEY_ESC)
	{
		cleanup(app);
		exit(0);
	}
	return (0);
}

int	on_close(t_app *app)
{
	cleanup(app);
	exit(0);
	return (0);
}

int	on_expose(t_app *app)
{
	mlx_put_image_to_window(app->mlx, app->win, app->img.ptr, 0, 0);
	return (0);
}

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
