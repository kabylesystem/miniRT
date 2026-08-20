/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   game_update.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ynabti <ynabti@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/06/19 14:12:41 by ynabti            #+#    #+#             */
/*   Updated: 2026/08/12 18:47:03 by ynabti           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "miniRT.h"

static int	reached_player(t_app *app, t_monster *m, double dist)
{
	if (dist >= 1.2 + m->size)
		return (0);
	app->game.lives--;
	app->game.hurt = 14;
	if (app->game.lives <= 0)
		app->game.done = 1;
	spawn_monster(app, m);
	return (1);
}

static void	update_monster(t_app *app, t_monster *m)
{
	t_vec3	eye;
	t_vec3	to_eye;

	if (!m->alive)
	{
		if (--m->respawn <= 0)
			spawn_monster(app, m);
		return ;
	}
	eye = app->scene.camera.position;
	to_eye = vec3_new(eye.x - m->pos.x, 0.0, eye.z - m->pos.z);
	if (reached_player(app, m, vec3_length(to_eye)))
		return ;
	to_eye = vec3_normalize(to_eye);
	m->pos = vec3_add(m->pos, vec3_scale(m->speed, to_eye));
	m->phase += 0.22;
	m->pos.y = app->game.floor_y + 1.7 * m->size + 0.18 * fabs(sin(m->phase));
	build_monster(m, to_eye);
}

void	game_update(t_app *app)
{
	int	i;

	i = 0;
	while (i < app->scene.monster_count && !app->game.done)
	{
		update_monster(app, &app->scene.monsters[i]);
		i++;
	}
}
