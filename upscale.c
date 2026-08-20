/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   upscale.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ynabti <ynabti@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/06/19 14:12:41 by ynabti            #+#    #+#             */
/*   Updated: 2026/08/12 18:47:03 by ynabti           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "miniRT.h"

static void	expand_rows(t_img *img)
{
	int	ly;
	int	x;
	int	ix;
	int	t;
	int	*src;

	ly = 0;
	while (ly < img->lh)
	{
		src = img->low + ly * img->lw;
		x = 0;
		while (x < img->w)
		{
			ix = coord(x, img->scale, img->lw, &t);
			if (t == 0)
				img->rows[ly * img->w + x] = src[ix];
			else
				img->rows[ly * img->w + x] = lerp(src[ix], src[ix + 1], t);
			x++;
		}
		ly++;
	}
}

static void	blend_row(t_img *img, unsigned int *dst, int *a, int t)
{
	int	x;
	int	*b;

	b = a + img->w;
	x = 0;
	if (t == 0)
	{
		while (x < img->w)
		{
			dst[x] = (unsigned int)a[x];
			x++;
		}
		return ;
	}
	while (x < img->w)
	{
		dst[x] = (unsigned int)lerp(a[x], b[x], t);
		x++;
	}
}

void	upscale_row(t_app *app, int y)
{
	t_img			*img;
	int				iy;
	int				t;
	unsigned int	*dst;

	img = &app->img;
	iy = coord(y, img->scale, img->lh, &t);
	dst = (unsigned int *)(img->addr + y * img->line_len);
	blend_row(img, dst, img->rows + iy * img->w, t);
}

void	upscale(t_app *app)
{
	expand_rows(&app->img);
	run_rows(app, make_job(0, app->img.h, 1, upscale_row));
}
