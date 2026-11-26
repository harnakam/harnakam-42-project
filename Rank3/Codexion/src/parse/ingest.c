/* ************************************************************************** */
/*                                                                            */
/*                                                       :::      ::::::::    */
/*   ingest.c                                          :+:      :+:    :+:    */
/*                                                   +:+ +:+         +:+      */
/*   By: harnakam <harnakam@student.42tokyo.jp>    #+#  +:+       +#+         */
/*                                               +#+#+#+#+#+   +#+            */
/*   Created: 2026/11/16 15:17:14 by harnakam         #+#    #+#              */
/*   Updated: 2026/11/16 15:23:45 by harnakam        ###   ########.fr        */
/*                                                                            */
/* ************************************************************************** */

#include "parse.h"
#include "codexion.h"

int	ingest_arg(t_config *config, t_arg kind, long value)
{
	if (kind == ARG_CODERS)
		config->number_of_coders = (int)value;
	else if (kind == ARG_BURNOUT)
		config->time_to_burnout = value;
	else if (kind == ARG_COMPILE)
		config->time_to_compile = value;
	else if (kind == ARG_DEBUG)
		config->time_to_debug = value;
	else if (kind == ARG_REFACTOR)
		config->time_to_refactor = value;
	else if (kind == ARG_REQUIRED)
		config->number_of_compiles_required = (int)value;
	else if (kind == ARG_COOLDOWN)
		config->dongle_cooldown = value;
	else
		return (ERR_ARG_KIND);
	return (VALID);
}

int	ingest_scheduler(t_config *config, const char *str)
{
	if (strcmp(str, "fifo") == 0)
		config->scheduler = CODEXION_FIFO;
	else if (strcmp(str, "edf") == 0)
		config->scheduler = CODEXION_EDF;
	else
		return (ERR_SCHEDULER);
	return (VALID);
}
