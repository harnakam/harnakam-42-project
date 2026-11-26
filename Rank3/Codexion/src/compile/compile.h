/* ************************************************************************** */
/*                                                                            */
/*                                                       :::      ::::::::    */
/*   compile.h                                         :+:      :+:    :+:    */
/*                                                   +:+ +:+         +:+      */
/*   By: harnakam <harnakam@student.42tokyo.jp>    #+#  +:+       +#+         */
/*                                               +#+#+#+#+#+   +#+            */
/*   Created: 2026/11/16 15:12:39 by harnakam         #+#    #+#              */
/*   Updated: 2026/11/17 17:49:46 by harnakam        ###   ########.fr        */
/*                                                                            */
/* ************************************************************************** */

#ifndef COMPILE_H
# define COMPILE_H

# include <pthread.h>
# include "codexion.h"
# include "coder.h"
# include "dongle.h"

typedef struct s_compile
{
	t_config		config;
	long			start_time;
	long			finish_time;
	t_coder			*coders;
	t_dongle		*dongles;
	pthread_cond_t	changed;
	unsigned long	sequence;
	int				remaining;
	pthread_mutex_t	stop_mutex;
	int				stop;
}	t_compile;

#endif
