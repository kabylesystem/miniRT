/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   keys.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ynabti <ynabti@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/06/19 14:12:41 by ynabti            #+#    #+#             */
/*   Updated: 2026/08/12 18:47:03 by ynabti           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "miniRT.h"

static int	move_action(int key)
{
	if (key == KEY_W || key == KEY_Z)
		return (ACT_FWD);
	if (key == KEY_S)
		return (ACT_BACK);
	if (key == KEY_A || key == KEY_Q)
		return (ACT_LEFT);
	if (key == KEY_D)
		return (ACT_RIGHT);
	if (key == KEY_E)
		return (ACT_UP);
	if (key == KEY_C)
		return (ACT_DOWN);
	return (-1);
}

int	key_action(int key)
{
	if (key == KEY_LEFT)
		return (ACT_TURN_L);
	if (key == KEY_RIGHT)
		return (ACT_TURN_R);
	if (key == KEY_UP)
		return (ACT_TURN_U);
	if (key == KEY_DOWN)
		return (ACT_TURN_D);
	return (move_action(key));
}

void	toggle_mouse_look(t_app *app)
{
	app->game.mouse_look = !app->game.mouse_look;
	if (app->game.mouse_look)
	{
		mlx_mouse_hide(app->mlx, app->win);
		mlx_mouse_move(app->mlx, app->win, app->img.w / 2, app->img.h / 2);
	}
	else
		mlx_mouse_show(app->mlx, app->win);
}

int	on_mouse_move(int x, int y, t_app *app)
{
	int	dx;
	int	dy;

	if (!app->game.mouse_look || app->menu)
		return (0);
	dx = x - app->img.w / 2;
	dy = y - app->img.h / 2;
	if (dx == 0 && dy == 0)
		return (0);
	camera_turn(&app->scene.camera, dx * MOUSE_SENS, dy * MOUSE_SENS);
	mlx_mouse_move(app->mlx, app->win, app->img.w / 2, app->img.h / 2);
	app->dirty = 1;
	return (0);
}

int	on_mouse_press(int button, int x, int y, t_app *app)
{
	if (button != 1)
		return (0);
	if (app->menu)
		menu_click(app, x, y);
	else
		game_shoot(app);
	return (0);
}
