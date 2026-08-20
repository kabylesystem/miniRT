/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   events.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ynabti <ynabti@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/08/03 16:52:07 by ynabti            #+#    #+#             */
/*   Updated: 2026/08/12 16:18:29 by ynabti           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "miniRT.h"

static void	cleanup(t_app *app)
{
	if (app->img.ptr)
		mlx_destroy_image(app->mlx, app->img.ptr);
	free(app->img.low);
	free(app->img.rows);
	if (app->win)
		mlx_destroy_window(app->mlx, app->win);
	if (app->mlx)
	{
		mlx_destroy_display(app->mlx);
		free(app->mlx);
	}
	scene_free(&app->scene);
}

static void	start_game_key(t_app *app)
{
	game_start(app);
	if (app->menu)
		menu_toggle(app);
	else if (!app->game.mouse_look)
		toggle_mouse_look(app);
}

int	on_key(int key, t_app *app)
{
	int	action;

	if (key == KEY_ESC)
	{
		cleanup(app);
		exit(0);
	}
	if (key == KEY_TAB)
		menu_toggle(app);
	else if (key == KEY_G)
		start_game_key(app);
	if (app->menu)
		return (0);
	if (key == KEY_M)
		toggle_mouse_look(app);
	else if (key == KEY_SPACE)
		game_shoot(app);
	action = key_action(key);
	if (action >= 0)
		app->held[action] = 1;
	return (0);
}

int	on_key_release(int key, t_app *app)
{
	int	action;

	action = key_action(key);
	if (action >= 0)
		app->held[action] = 0;
	return (0);
}

int	on_close(t_app *app)
{
	cleanup(app);
	exit(0);
	return (0);
}
