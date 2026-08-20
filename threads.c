/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   threads.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ynabti <ynabti@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/06/19 14:12:41 by ynabti            #+#    #+#             */
/*   Updated: 2026/08/12 18:47:03 by ynabti           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "miniRT.h"

int	render_speedup(void)
{
	return (1);
}

void	compute_scale(t_app *app)
{
	app->move_scale = 1;
	while ((app->img.w / app->move_scale) * (app->img.h / app->move_scale)
		> app->budget * render_speedup())
		app->move_scale++;
}

t_job	make_job(int start, int end, int step, void (*fn)(t_app *app, int y))
{
	t_job	job;

	job.app = NULL;
	job.start = start;
	job.end = end;
	job.step = step;
	job.tid = 0;
	job.fn = fn;
	return (job);
}

void	run_rows(t_app *app, t_job job)
{
	int	y;

	y = job.start;
	while (y < job.end)
	{
		job.fn(app, y);
		y += job.step;
	}
}
