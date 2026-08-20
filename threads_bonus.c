/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   threads_bonus.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ynabti <ynabti@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/06/19 14:12:41 by ynabti            #+#    #+#             */
/*   Updated: 2026/08/12 18:47:03 by ynabti           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "miniRT.h"
#include <pthread.h>

int	render_speedup(void)
{
	return (THREADS * 3 / 8);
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

static void	*row_worker(void *ptr)
{
	t_job	*job;
	int		y;

	job = ptr;
	y = job->start + job->tid * job->step;
	while (y < job->end)
	{
		job->fn(job->app, y);
		y += job->step * THREADS;
	}
	return (NULL);
}

void	run_rows(t_app *app, t_job job)
{
	pthread_t	tid[THREADS];
	t_job		jobs[THREADS];
	int			i;

	i = 0;
	while (i < THREADS)
	{
		jobs[i] = job;
		jobs[i].app = app;
		jobs[i].tid = i;
		if (pthread_create(&tid[i], NULL, row_worker, &jobs[i]) != 0)
		{
			row_worker(&jobs[i]);
			tid[i] = 0;
		}
		i++;
	}
	i = 0;
	while (i < THREADS)
	{
		if (tid[i] != 0)
			pthread_join(tid[i], NULL);
		i++;
	}
}
