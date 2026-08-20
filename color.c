/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   color.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ynabti <ynabti@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/07/29 14:09:48 by ynabti            #+#    #+#             */
/*   Updated: 2026/08/08 17:29:13 by ynabti           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "miniRT.h"

static int	clamp_channel(int v)
{
	if (v < 0)
		return (0);
	if (v > 255)
		return (255);
	return (v);
}

int	color_to_int(t_color c)
{
	int	r;
	int	g;
	int	b;

	r = clamp_channel(c.r);
	g = clamp_channel(c.g);
	b = clamp_channel(c.b);
	return ((r << 16) | (g << 8) | b);
}

t_color	color_scale(t_color c, double f)
{
	t_color	res;

	res.r = clamp_channel((int)(c.r * f));
	res.g = clamp_channel((int)(c.g * f));
	res.b = clamp_channel((int)(c.b * f));
	return (res);
}

t_color	color_add(t_color a, t_color b)
{
	t_color	res;

	res.r = clamp_channel(a.r + b.r);
	res.g = clamp_channel(a.g + b.g);
	res.b = clamp_channel(a.b + b.b);
	return (res);
}

t_color	rgb(int r, int g, int b)
{
	t_color	c;

	c.r = r;
	c.g = g;
	c.b = b;
	return (c);
}
