/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   monster.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ynabti <ynabti@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/06/19 14:12:41 by ynabti            #+#    #+#             */
/*   Updated: 2026/08/12 18:47:03 by ynabti           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "miniRT.h"

static void	set_sphere(t_object *p, t_vec3 center, double d, t_color c)
{
	p->type = OBJ_SPHERE;
	p->next = NULL;
	p->data.sphere.center = center;
	p->data.sphere.diameter = d;
	p->data.sphere.color = c;
}

static void	build_face(t_monster *m, t_vec3 f, t_vec3 r)
{
	t_vec3	up;
	t_vec3	base;
	t_vec3	side;

	up = vec3_new(0, 1, 0);
	side = vec3_scale(0.40, r);
	base = vec3_add(m->pos, vec3_scale(0.70, f));
	base = vec3_add(base, vec3_scale(0.38, up));
	set_sphere(&m->parts[1], vec3_add(base, side), 0.55, rgb(250, 250, 250));
	set_sphere(&m->parts[2], vec3_sub(base, side), 0.55, rgb(250, 250, 250));
	side = vec3_scale(0.38, r);
	base = vec3_add(m->pos, vec3_scale(0.94, f));
	base = vec3_add(base, vec3_scale(0.38, up));
	set_sphere(&m->parts[3], vec3_add(base, side), 0.26, rgb(10, 10, 10));
	set_sphere(&m->parts[4], vec3_sub(base, side), 0.26, rgb(10, 10, 10));
	base = vec3_add(m->pos, vec3_scale(0.86, f));
	base = vec3_sub(base, vec3_scale(0.28, up));
	set_sphere(&m->parts[5], base, 0.40, rgb(40, 5, 10));
}

static void	scale_parts(t_monster *m)
{
	int			i;
	t_object	*p;

	i = 0;
	while (i < PART_COUNT)
	{
		p = &m->parts[i];
		if (p->type == OBJ_SPHERE)
		{
			p->data.sphere.center = vec3_add(m->pos, vec3_scale(m->size,
						vec3_sub(p->data.sphere.center, m->pos)));
			p->data.sphere.diameter *= m->size;
		}
		else
		{
			p->data.cylinder.center = vec3_add(m->pos, vec3_scale(m->size,
						vec3_sub(p->data.cylinder.center, m->pos)));
			p->data.cylinder.diameter *= m->size;
			p->data.cylinder.height *= m->size;
		}
		i++;
	}
}

void	build_monster(t_monster *m, t_vec3 f)
{
	t_vec3	r;
	t_color	body;

	r = vec3_new(f.z, 0.0, -f.x);
	body = rgb(80, 205, 120);
	if (m->hp == 2)
		body = rgb(235, 170, 50);
	else if (m->hp <= 1)
		body = rgb(230, 70, 70);
	set_sphere(&m->parts[0], m->pos, 1.8, body);
	build_face(m, f, r);
	build_limbs(m, r);
	scale_parts(m);
}
