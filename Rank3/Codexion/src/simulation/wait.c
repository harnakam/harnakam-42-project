/* ************************************************************************** */
/*                                                                            */
/*                                                       :::      ::::::::    */
/*   wait.c                                            :+:      :+:    :+:    */
/*                                                   +:+ +:+         +:+      */
/*   By: harnakam <harnakam@student.42tokyo.jp>    #+#  +:+       +#+         */
/*                                               +#+#+#+#+#+   +#+            */
/*   Created: 2026/11/16 15:12:39 by harnakam         #+#    #+#              */
/*   Updated: 2026/11/17 17:49:46 by harnakam        ###   ########.fr        */
/*                                                                            */
/* ************************************************************************** */

#include "simulation.h"

long	after(long now, long delay)
{
	if (delay > LONG_MAX - now)
		return (LONG_MAX);
	return (now + delay);
}

void	wait_until(t_compile *sim, long end)
{
	long	remaining;

	if (end == LONG_MAX)
	{
		pthread_cond_wait(&sim->changed, &sim->stop_mutex);
		return ;
	}
	remaining = end - get_time();
	if (remaining <= 0)
		return ;
	if (remaining > 2)
		remaining = 2;
	pthread_mutex_unlock(&sim->stop_mutex);
	usleep(remaining * 1000);
	pthread_mutex_lock(&sim->stop_mutex);
}

int	pause_phase(t_compile *sim, long end)
{
	while (!sim->stop && sim->remaining && get_time() < end)
		wait_until(sim, end);
	return (!sim->stop && sim->remaining);
}
