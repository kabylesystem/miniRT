/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   monster_limbs.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ynabti <ynabti@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/06/19 14:12:41 by ynabti            #+#    #+#             */
/*   Updated: 2026/08/12 18:47:03 by ynabti           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "miniRT.h"

static t_cylinder	make_cyl(t_vec3 center, t_vec3 axis, double d, double h)
{
	t_cylinder	cyl;

	cyl.center = center;
	cyl.axis = vec3_normalize(axis);
	cyl.diameter = d;
	cyl.height = h;
	cyl.color = rgb(120, 70, 40);
	return (cyl);
}

static void	add_cyl(t_monster *m, int idx, t_cylinder cyl, t_color c)
{
	m->parts[idx].type = OBJ_CYLINDER;
	m->parts[idx].next = NULL;
	cyl.color = c;
	m->parts[idx].data.cylinder = cyl;
}

void	build_limbs(t_monster *m, t_vec3 r)
{
	t_vec3	up;
	t_vec3	top;
	t_vec3	bot;
	t_vec3	side;

	up = vec3_new(0, 1, 0);
	top = vec3_add(m->pos, vec3_scale(1.05, up));
	bot = vec3_sub(m->pos, vec3_scale(1.25, up));
	side = vec3_scale(0.45, r);
	add_cyl(m, 6, make_cyl(vec3_add(top, side), vec3_add(up, side), 0.26, 0.7),
		rgb(120, 70, 40));
	add_cyl(m, 7, make_cyl(vec3_sub(top, side), vec3_sub(up, side), 0.26, 0.7),
		rgb(120, 70, 40));
	side = vec3_scale(0.38, r);
	add_cyl(m, 8, make_cyl(vec3_add(bot, side), up, 0.32, 0.9),
		rgb(60, 60, 70));
	add_cyl(m, 9, make_cyl(vec3_sub(bot, side), up, 0.32, 0.9),
		rgb(60, 60, 70));
}
