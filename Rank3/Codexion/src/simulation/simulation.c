/* ************************************************************************** */
/*                                                                            */
/*                                                       :::      ::::::::    */
/*   simulation.c                                      :+:      :+:    :+:    */
/*                                                   +:+ +:+         +:+      */
/*   By: harnakam <harnakam@student.42tokyo.jp>    #+#  +:+       +#+         */
/*                                               +#+#+#+#+#+   +#+            */
/*   Created: 2026/11/16 15:12:39 by harnakam         #+#    #+#              */
/*   Updated: 2026/11/17 17:49:46 by harnakam        ###   ########.fr        */
/*                                                                            */
/* ************************************************************************** */

#include "simulation.h"

static int	run(t_compile *s)
{
	int	status;

	if (pthread_mutex_init(&s->stop_mutex, NULL))
		return (ERR_MUTEX);
	status = pthread_cond_init(&s->changed, NULL);
	if (status)
		status = ERR_CONDITION;
	else
	{
		status = start_threads(s);
		pthread_cond_destroy(&s->changed);
	}
	pthread_mutex_destroy(&s->stop_mutex);
	return (status);
}

int	simulate(t_config *config)
{
	t_compile	s;
	size_t		n;
	int			status;

	if (!config->number_of_compiles_required)
		return (0);
	memset(&s, 0, sizeof(s));
	s.config = *config;
	s.remaining = config->number_of_coders;
	n = s.remaining;
	if (n > SIZE_MAX / sizeof(t_coder) || n > SIZE_MAX / sizeof(t_dongle))
		return (ERR_MEMORY);
	s.coders = malloc(n * sizeof(t_coder));
	s.dongles = malloc(n * sizeof(t_dongle));
	status = ERR_MEMORY;
	if (s.coders && s.dongles)
		status = run(&s);
	free(s.coders);
	free(s.dongles);
	return (status);
}
