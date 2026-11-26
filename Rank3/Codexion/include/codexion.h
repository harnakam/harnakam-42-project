/* ************************************************************************** */
/*                                                                            */
/*                                                       :::      ::::::::    */
/*   codexion.h                                        :+:      :+:    :+:    */
/*                                                   +:+ +:+         +:+      */
/*   By: harnakam <harnakam@student.42tokyo.jp>    #+#  +:+       +#+         */
/*                                               +#+#+#+#+#+   +#+            */
/*   Created: 2026/11/12 12:03:49 by harnakam         #+#    #+#              */
/*   Updated: 2026/11/16 10:27:37 by harnakam        ###   ########.fr        */
/*                                                                            */
/* ************************************************************************** */

#ifndef CODEXION_H
# define CODEXION_H

# include "parse.h"
# include "utils.h"
# include <pthread.h>
# include <sys/time.h>
# include <limits.h>
# include <time.h>
# include <unistd.h>
# include <stdlib.h>
# include <stdio.h>
# include <string.h>
# include <stdint.h>

typedef enum e_scheduler
{
	CODEXION_FIFO,
	CODEXION_EDF
}	t_scheduler;

typedef struct s_config
{
	int			number_of_coders;
	long		time_to_burnout;
	long		time_to_compile;
	long		time_to_debug;
	long		time_to_refactor;
	int			number_of_compiles_required;
	long		dongle_cooldown;
	t_scheduler	scheduler;
}	t_config;

int	parse_args(int argc, char **argv, t_config *config);
int	ingest_arg(t_config *config, t_arg kind, long value);
int	ingest_scheduler(t_config *config, const char *str);

#endif
