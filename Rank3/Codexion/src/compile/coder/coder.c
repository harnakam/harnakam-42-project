/* ************************************************************************** */
/*                                                                            */
/*                                                       :::      ::::::::    */
/*   coder.c                                           :+:      :+:    :+:    */
/*                                                   +:+ +:+         +:+      */
/*   By: harnakam <harnakam@student.42tokyo.jp>    #+#  +:+       +#+         */
/*                                               +#+#+#+#+#+   +#+            */
/*   Created: 2026/11/16 15:12:39 by harnakam         #+#    #+#              */
/*   Updated: 2026/11/17 17:49:46 by harnakam        ###   ########.fr        */
/*                                                                            */
/* ************************************************************************** */

#include "simulation.h"

static int	quota_reached(t_coder *c, t_compile *s)
{
	if (c->compile_count < s->config.number_of_compiles_required
		&& ++c->compile_count == s->config.number_of_compiles_required)
		s->remaining--;
	if (!s->remaining)
	{
		s->finish_time = get_time();
		return (1);
	}
	return (0);
}

static int	cycle(t_coder *c)
{
	t_compile	*s;
	long		now;

	s = c->compile;
	now = c->last_compile_start;
	event(c, now, "has taken a dongle");
	event(c, now, "has taken a dongle");
	event(c, now, "is compiling");
	pthread_cond_broadcast(&s->changed);
	if (!pause_phase(s, after(now, s->config.time_to_compile)))
		return (0);
	release_pair(c);
	if (quota_reached(c, s))
		return (0);
	now = get_time();
	event(c, now, "is debugging");
	if (!pause_phase(s, after(now, s->config.time_to_debug)))
		return (0);
	now = get_time();
	event(c, now, "is refactoring");
	return (pause_phase(s, after(now, s->config.time_to_refactor)));
}

void	*work(void *arg)
{
	t_coder		*c;
	t_compile	*s;

	c = arg;
	s = c->compile;
	pthread_mutex_lock(&s->stop_mutex);
	while (!s->stop && acquire(c))
	{
		if (!cycle(c))
			break ;
		pthread_mutex_unlock(&s->stop_mutex);
		pthread_mutex_lock(&s->stop_mutex);
	}
	pthread_cond_broadcast(&s->changed);
	pthread_mutex_unlock(&s->stop_mutex);
	return (NULL);
}
