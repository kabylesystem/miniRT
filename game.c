/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   game.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ynabti <ynabti@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/06/19 14:12:41 by ynabti            #+#    #+#             */
/*   Updated: 2026/08/12 18:47:03 by ynabti           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "miniRT.h"

double	game_rand(t_app *app)
{
	app->game.seed = app->game.seed * 1103515245u + 12345u;
	return (((app->game.seed >> 16) & 0x7fff) / 32767.0);
}

static double	find_floor(t_scene *scene)
{
	t_object	*obj;

	obj = scene->objects;
	while (obj)
	{
		if (obj->type == OBJ_PLANE && fabs(obj->data.plane.normal.y) > 0.9)
			return (obj->data.plane.point.y);
		obj = obj->next;
	}
	return (-2.0);
}

void	spawn_monster(t_app *app, t_monster *m)
{
	double	angle;
	double	dist;
	t_vec3	eye;

	eye = app->scene.camera.position;
	angle = atan2(app->scene.camera.orientation.z,
			app->scene.camera.orientation.x) + 2.4 * (game_rand(app) - 0.5);
	dist = 16.0 + 8.0 * game_rand(app);
	m->size = app->game.size;
	m->pos = vec3_new(eye.x + dist * cos(angle),
			app->game.floor_y + 1.7 * m->size, eye.z + dist * sin(angle));
	m->alive = 1;
	m->hp = 3;
	m->respawn = 0;
	m->speed = (0.07 + 0.015 * app->game.wave) * app->game.speed_k;
	m->phase = 6.2832 * game_rand(app);
	build_monster(m, vec3_normalize(vec3_new(eye.x - m->pos.x, 0.0,
				eye.z - m->pos.z)));
}

void	game_start(t_app *app)
{
	int	i;

	app->game.active = 1;
	app->game.done = 0;
	app->game.score = 0;
	app->game.kills = 0;
	app->game.shots = 0;
	app->game.lives = START_LIVES;
	app->game.hurt = 0;
	app->game.wave = 1;
	app->game.seed = 777u;
	app->game.floor_y = find_floor(&app->scene);
	app->scene.monster_count = 3;
	i = 0;
	while (i < app->scene.monster_count)
		spawn_monster(app, &app->scene.monsters[i++]);
}

void	game_defaults(t_game *game)
{
	game->active = 0;
	game->done = 0;
	game->mouse_look = 0;
	game->aim_hot = 0;
	game->hurt = 0;
	game->size = 1.0;
	game->speed_k = 1.0;
}
