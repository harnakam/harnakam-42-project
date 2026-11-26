/* ************************************************************************** */
/*                                                                            */
/*                                                       :::      ::::::::    */
/*   monitor.c                                         :+:      :+:    :+:    */
/*                                                   +:+ +:+         +:+      */
/*   By: harnakam <harnakam@student.42tokyo.jp>    #+#  +:+       +#+         */
/*                                               +#+#+#+#+#+   +#+            */
/*   Created: 2026/11/16 15:12:39 by harnakam         #+#    #+#              */
/*   Updated: 2026/11/17 17:49:46 by harnakam        ###   ########.fr        */
/*                                                                            */
/* ************************************************************************** */

#include "simulation.h"
#include "burnout.h"

static t_coder	*earliest(t_compile *s)
{
	t_coder	*first;
	int		i;

	first = s->coders;
	i = 1;
	while (i < s->config.number_of_coders)
	{
		if (s->coders[i].last_compile_start < first->last_compile_start)
			first = &s->coders[i];
		i++;
	}
	return (first);
}

void	*monitor(void *arg)
{
	t_compile	*s;
	t_coder		*c;
	long		end;
	long		now;

	s = arg;
	pthread_mutex_lock(&s->stop_mutex);
	while (!s->stop)
	{
		c = earliest(s);
		end = after(c->last_compile_start, s->config.time_to_burnout);
		now = get_time();
		if ((s->remaining && now >= end) || s->finish_time >= end)
		{
			event(c, now, "burned out");
			s->stop = 1;
		}
		else if (!s->remaining)
			s->stop = 1;
		else
			wait_until(s, end);
	}
	pthread_cond_broadcast(&s->changed);
	pthread_mutex_unlock(&s->stop_mutex);
	return (NULL);
}
