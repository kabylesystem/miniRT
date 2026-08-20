/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   hud.c                                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ynabti <ynabti@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/06/19 14:12:41 by ynabti            #+#    #+#             */
/*   Updated: 2026/08/12 18:47:03 by ynabti           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "miniRT.h"

static char	*put_str(char *dst, const char *s)
{
	while (*s)
		*dst++ = *s++;
	*dst = '\0';
	return (dst);
}

static char	*put_num(char *dst, int n)
{
	if (n >= 10)
		dst = put_num(dst, n / 10);
	*dst++ = '0' + n % 10;
	*dst = '\0';
	return (dst);
}

static void	hud_game(t_app *app)
{
	char	buf[96];
	char	*p;
	int		x;

	p = put_str(buf, "SCORE ");
	p = put_num(p, app->game.score);
	p = put_str(p, "   VAGUE ");
	p = put_num(p, app->game.wave);
	p = put_str(p, "   TUES ");
	p = put_num(p, app->game.kills);
	p = put_str(p, "   TIRS ");
	p = put_num(p, app->game.shots);
	x = 16 + START_LIVES * (HEART_SIZE + 8) + 16;
	draw_text(&app->img, text_at(x, 50, 4, 0xFFD740), buf);
	if (!app->game.done)
		return ;
	x = app->img.w / 2 - text_width("GAME OVER", 8) / 2;
	draw_text(&app->img, text_at(x, app->img.h / 2 - 90, 8, 0xFF4040),
		"GAME OVER");
	p = put_str(buf, "SCORE ");
	p = put_num(p, app->game.score);
	p = put_str(p, "   G POUR REJOUER");
	x = app->img.w / 2 - text_width(buf, 4) / 2;
	draw_text(&app->img, text_at(x, app->img.h / 2, 4, 0xFFFFFF), buf);
}

void	draw_hud(t_app *app)
{
	draw_text(&app->img, text_at(16, 10, menu_scale(app->img.w), 0xE0E0E0),
		"ZQSD BOUGER   SOURIS VISER   CLIC TIRER   G JOUER"
		"   TAB MENU   ESC QUITTER");
	if (app->game.active)
	{
		draw_crosshair(&app->img, app->game.aim_hot);
		draw_lives(app);
		if (app->game.hurt > 0 && app->game.hurt-- > 0)
			tint_border(&app->img, 40);
		hud_game(app);
	}
}

void	draw_frame(t_app *app)
{
	draw_hud(app);
	if (app->menu)
	{
		darken_panel(&app->img);
		draw_menu(app);
	}
	mlx_put_image_to_window(app->mlx, app->win, app->img.ptr, 0, 0);
}
