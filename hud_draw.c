/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   hud_draw.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ynabti <ynabti@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/06/19 14:12:41 by ynabti            #+#    #+#             */
/*   Updated: 2026/08/12 18:47:03 by ynabti           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "miniRT.h"

void	draw_crosshair(t_img *img, int hot)
{
	int	i;
	int	color;

	color = 0xFFFFFF;
	if (hot)
		color = 0xFF3030;
	i = -12;
	while (i <= 12)
	{
		if (i < -4 || i > 4)
		{
			put_pixel(img, img->w / 2 + i, img->h / 2, color);
			put_pixel(img, img->w / 2, img->h / 2 + i, color);
		}
		i++;
	}
}

static int	in_heart(int px, int py, int size)
{
	double	x;
	double	y;
	double	k;

	x = (px - size / 2.0) / (size * 0.42);
	y = (size * 0.62 - py) / (size * 0.42);
	k = x * x + y * y - 1.0;
	return (k * k * k - x * x * y * y * y <= 0.0);
}

static void	draw_heart(t_img *img, int x0, int y0, int color)
{
	int	px;
	int	py;

	py = 0;
	while (py < HEART_SIZE)
	{
		px = 0;
		while (px < HEART_SIZE)
		{
			if (in_heart(px, py, HEART_SIZE))
				put_pixel(img, x0 + px, y0 + py, color);
			px++;
		}
		py++;
	}
}

void	draw_lives(t_app *app)
{
	int	i;
	int	color;

	i = 0;
	while (i < START_LIVES)
	{
		color = 0x3A3A44;
		if (i < app->game.lives)
			color = 0xE8303C;
		draw_heart(&app->img, 16 + i * (HEART_SIZE + 8), 40, color);
		i++;
	}
}

void	tint_border(t_img *img, int band)
{
	int	x;
	int	y;
	int	*px;

	y = 0;
	while (y < img->h)
	{
		x = 0;
		while (x < img->w)
		{
			if (x < band || y < band || x >= img->w - band
				|| y >= img->h - band)
			{
				px = (int *)(img->addr + y * img->line_len
						+ x * (img->bpp / 8));
				*px = ((*px >> 1) & 0x7F7F7F) | 0x800000;
			}
			x++;
		}
		y++;
	}
}
