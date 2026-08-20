/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   upscale_utils.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ynabti <ynabti@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/06/19 14:12:41 by ynabti            #+#    #+#             */
/*   Updated: 2026/08/12 18:47:03 by ynabti           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "miniRT.h"

int	lerp(int a, int b, int t)
{
	unsigned int	rb;
	unsigned int	g;

	rb = (((unsigned int)a & 0xFF00FFu) * (256 - t)
			+ ((unsigned int)b & 0xFF00FFu) * t) >> 8 & 0xFF00FFu;
	g = (((unsigned int)a & 0x00FF00u) * (256 - t)
			+ ((unsigned int)b & 0x00FF00u) * t) >> 8 & 0x00FF00u;
	return ((int)(rb | g));
}

int	coord(int out, int scale, int max, int *t)
{
	int	f;
	int	i;

	f = ((out << 8) + 128) / scale - 128;
	if (f < 0)
		f = 0;
	i = f >> 8;
	*t = f & 255;
	if (i >= max - 1)
	{
		i = max - 1;
		*t = 0;
	}
	return (i);
}
