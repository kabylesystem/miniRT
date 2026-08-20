/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   bonus.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ynabti <ynabti@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/06/19 14:12:41 by ynabti            #+#    #+#             */
/*   Updated: 2026/08/12 18:47:03 by ynabti           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "miniRT.h"

static int	tile_index(double coord)
{
	return ((int)floor((coord + 0.0001) / CHECK_SIZE));
}

t_color	checker_color(t_vec3 point, t_color color)
{
	int	k;

	k = tile_index(point.x) + tile_index(point.y) + tile_index(point.z);
	if (k % 2 == 0)
		return (color);
	return (color_scale(color, 0.3));
}

double	specular_term(t_hit hit, t_vec3 ldir, t_vec3 eye)
{
	t_vec3	view;
	t_vec3	half;
	double	d;

	view = vec3_normalize(vec3_sub(eye, hit.point));
	half = vec3_normalize(vec3_add(ldir, view));
	d = vec3_dot(hit.normal, half);
	if (d <= 0.0)
		return (0.0);
	return (SPEC_STRENGTH * pow(d, SPEC_SHININESS));
}
