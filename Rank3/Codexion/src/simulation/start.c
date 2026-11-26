/* ************************************************************************** */
/*                                                                            */
/*                                                       :::      ::::::::    */
/*   start.c                                           :+:      :+:    :+:    */
/*                                                   +:+ +:+         +:+      */
/*   By: harnakam <harnakam@student.42tokyo.jp>    #+#  +:+       +#+         */
/*                                               +#+#+#+#+#+   +#+            */
/*   Created: 2026/11/16 15:12:39 by harnakam         #+#    #+#              */
/*   Updated: 2026/11/17 17:49:46 by harnakam        ###   ########.fr        */
/*                                                                            */
/* ************************************************************************** */

#include "simulation.h"
#include "burnout.h"

int	start_threads(t_compile *s)
{
	pthread_t	watcher;
	int			count;
	int			failed;
	int			i;

	pthread_mutex_lock(&s->stop_mutex);
	count = launch_coders(s);
	failed = count != s->config.number_of_coders
		|| pthread_create(&watcher, NULL, monitor, s);
	s->stop = failed;
	s->start_time = get_time();
	i = 0;
	while (i < count)
		s->coders[i++].last_compile_start = s->start_time;
	pthread_mutex_unlock(&s->stop_mutex);
	while (count)
		pthread_join(s->coders[--count].thread, NULL);
	if (!failed)
		pthread_join(watcher, NULL);
	if (failed)
		return (ERR_THREAD);
	return (VALID);
}
