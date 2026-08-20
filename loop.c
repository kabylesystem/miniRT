/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   loop.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ynabti <ynabti@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/06/19 14:12:41 by ynabti            #+#    #+#             */
/*   Updated: 2026/08/12 18:47:03 by ynabti           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "miniRT.h"

int	monster_index(t_scene *scene, t_object *obj)
{
	int	i;

	i = 0;
	while (i < scene->monster_count)
	{
		if (obj >= scene->monsters[i].parts
			&& obj < scene->monsters[i].parts + PART_COUNT)
			return (i);
		i++;
	}
	return (-1);
}

void	game_shoot(t_app *app)
{
	t_ray		ray;
	t_hit		hit;
	t_monster	*m;

	if (!app->game.active || app->game.done)
		return ;
	app->game.shots++;
	ray = camera_ray(app->scene.camera, app->img.w / 2, app->img.h / 2);
	if (!closest_hit(&app->scene, ray, &hit)
		|| monster_index(&app->scene, hit.obj) < 0)
		return ;
	m = &app->scene.monsters[monster_index(&app->scene, hit.obj)];
	if (!m->alive)
		return ;
	m->hp--;
	if (m->hp > 0)
		return ;
	m->alive = 0;
	m->respawn = 25;
	app->game.kills++;
	app->game.score += 10 * app->game.wave;
	app->game.wave = 1 + app->game.kills / 5;
	if (app->scene.monster_count < MAX_MONSTERS
		&& app->scene.monster_count < 2 + app->game.wave)
		spawn_monster(app, &app->scene.monsters[app->scene.monster_count++]);
}

static void	update_aim(t_app *app)
{
	t_ray	ray;
	t_hit	hit;

	app->game.aim_hot = 0;
	if (!app->game.active)
		return ;
	ray = camera_ray(app->scene.camera, app->img.w / 2, app->img.h / 2);
	if (closest_hit(&app->scene, ray, &hit)
		&& monster_index(&app->scene, hit.obj) >= 0)
		app->game.aim_hot = 1;
}

static void	render_moving(t_app *app)
{
	app->dirty = 0;
	update_aim(app);
	app->scale = app->move_scale;
	app->row = 0;
	while (!render_pass(app))
		;
	draw_frame(app);
}

int	on_loop(t_app *app)
{
	int	moving;

	if (app->menu)
		moving = 0;
	else
		moving = update_camera(app);
	if (app->game.active && !app->game.done && !app->menu)
	{
		game_update(app);
		moving = 1;
	}
	if (moving || app->dirty)
		render_moving(app);
	else if (app->scale >= 1)
	{
		if (render_pass(app))
			draw_frame(app);
	}
	return (0);
}
