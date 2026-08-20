/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   menu_apply.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ynabti <ynabti@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/06/19 14:12:41 by ynabti            #+#    #+#             */
/*   Updated: 2026/08/12 18:47:03 by ynabti           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "miniRT.h"

int	menu_scale(int w)
{
	if (w >= 1400)
		return (3);
	return (2);
}

void	darken_panel(t_img *img)
{
	int	x;
	int	y;
	int	*px;

	y = img->h / 2 - 75 * menu_scale(img->w);
	while (y < img->h / 2 + 75 * menu_scale(img->w))
	{
		x = img->w / 2 - 170 * menu_scale(img->w);
		while (x < img->w / 2 + 170 * menu_scale(img->w))
		{
			px = (int *)(img->addr + y * img->line_len + x * (img->bpp / 8));
			*px = (*px >> 2) & 0x3F3F3F;
			x++;
		}
		y++;
	}
}

void	menu_toggle(t_app *app)
{
	app->menu = !app->menu;
	if (app->menu && app->game.mouse_look)
		toggle_mouse_look(app);
	else if (!app->menu && app->game.active && !app->game.done
		&& !app->game.mouse_look)
		toggle_mouse_look(app);
	app->dirty = 1;
}

static double	pick3(int v, double a, double b, double c)
{
	if (v == 0)
		return (a);
	if (v == 1)
		return (b);
	return (c);
}

void	menu_apply(t_app *app, int row)
{
	int	i;
	int	v;

	v = app->setting[row];
	if (row == 0)
		app->game.size = pick3(v, 0.7, 1.0, 1.5);
	else if (row == 1)
		app->game.speed_k = pick3(v, 0.6, 1.0, 1.7);
	else if (row == 2)
	{
		app->budget = (int)pick3(v, 35000, 70000, 130000);
		compute_scale(app);
	}
	else if (row == 3)
		resize_window(app, pick3(v, 0.5, 0.66, 1.0));
	i = 0;
	while (i < app->scene.monster_count)
	{
		app->scene.monsters[i].size = app->game.size;
		app->scene.monsters[i].speed = (0.07 + 0.015 * app->game.wave)
			* app->game.speed_k;
		i++;
	}
	app->dirty = 1;
}
