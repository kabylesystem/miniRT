/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   font.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ynabti <ynabti@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/06/19 14:12:41 by ynabti            #+#    #+#             */
/*   Updated: 2026/08/12 18:47:03 by ynabti           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "miniRT.h"

static void	fill_square(t_img *img, t_text t, int x, int y)
{
	int	dx;
	int	dy;

	dy = 0;
	while (dy < t.scale)
	{
		dx = 0;
		while (dx < t.scale)
		{
			put_pixel(img, x + dx, y + dy, t.color);
			dx++;
		}
		dy++;
	}
}

static void	draw_glyph(t_img *img, t_text t, const char *g)
{
	int	row;
	int	col;

	row = 0;
	while (row < 7)
	{
		col = 0;
		while (col < 5)
		{
			if (g[row * 5 + col] == '#')
				fill_square(img, t, t.x + col * t.scale, t.y + row * t.scale);
			col++;
		}
		row++;
	}
}

int	text_width(const char *s, int scale)
{
	int	n;

	n = 0;
	while (s[n])
		n++;
	return (n * 6 * scale - scale);
}

void	draw_text(t_img *img, t_text t, const char *s)
{
	while (*s)
	{
		if (*s != ' ')
			draw_glyph(img, t, glyph(*s));
		t.x += 6 * t.scale;
		s++;
	}
}

t_text	text_at(int x, int y, int scale, int color)
{
	t_text	t;

	t.x = x;
	t.y = y;
	t.scale = scale;
	t.color = color;
	return (t);
}
