/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   menu.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ynabti <ynabti@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/06/19 14:12:41 by ynabti            #+#    #+#             */
/*   Updated: 2026/08/12 18:47:03 by ynabti           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "miniRT.h"

static const char	*row_text(int row)
{
	if (row == 0)
		return ("Monstres|petits|normaux|grands");
	if (row == 1)
		return ("Vitesse|lente|normale|rapide");
	if (row == 2)
		return ("Qualite|fluide|equilibre|nette");
	return ("Fenetre|petite|moyenne|grande");
}

static void	field(const char *s, int n, char *buf)
{
	while (n > 0 && *s)
	{
		if (*s == '|')
			n--;
		s++;
	}
	while (*s && *s != '|')
		*buf++ = *s++;
	*buf = '\0';
}

static void	draw_row(t_app *app, int row, int x0, int y)
{
	char	buf[32];
	int		col;
	int		color;
	int		ms;

	ms = menu_scale(app->img.w);
	field(row_text(row), 0, buf);
	draw_text(&app->img, text_at(x0 + 10 * ms, y, ms, 0xFFFFFF), buf);
	col = 0;
	while (col < 3)
	{
		field(row_text(row), col + 1, buf);
		color = 0x9A9A9A;
		if (app->setting[row] == col)
			color = 0xFFD740;
		draw_text(&app->img, text_at(x0 + 110 * ms + 70 * ms * col, y, ms,
				color), buf);
		col++;
	}
}

void	draw_menu(t_app *app)
{
	int	ms;
	int	x0;
	int	y0;
	int	row;

	ms = menu_scale(app->img.w);
	x0 = app->img.w / 2 - 170 * ms;
	y0 = app->img.h / 2 - 75 * ms;
	draw_text(&app->img, text_at(x0 + 10 * ms, y0 + 10 * ms, ms, 0xFFFFFF),
		"MENU   TAB FERMER   CLIC CHOISIR   G REJOUER");
	row = 0;
	while (row < MENU_ROWS)
	{
		draw_row(app, row, x0, y0 + 36 * ms + 24 * ms * row);
		row++;
	}
}

void	menu_click(t_app *app, int x, int y)
{
	int	ms;
	int	row;
	int	col;

	ms = menu_scale(app->img.w);
	x -= app->img.w / 2 - 170 * ms + 105 * ms;
	y -= app->img.h / 2 - 75 * ms + 31 * ms;
	if (x < 0 || y < 0)
		return ;
	row = y / (24 * ms);
	col = x / (70 * ms);
	if (row >= MENU_ROWS || col >= 3)
		return ;
	app->setting[row] = col;
	menu_apply(app, row);
}
