/* ************************************************************************** */
/*                                                                            */
/*                                                       :::      ::::::::    */
/*   coder.h                                           :+:      :+:    :+:    */
/*                                                   +:+ +:+         +:+      */
/*   By: harnakam <harnakam@student.42tokyo.jp>    #+#  +:+       +#+         */
/*                                               +#+#+#+#+#+   +#+            */
/*   Created: 2026/11/16 15:12:39 by harnakam         #+#    #+#              */
/*   Updated: 2026/11/17 17:49:46 by harnakam        ###   ########.fr        */
/*                                                                            */
/* ************************************************************************** */

#ifndef CODER_H
# define CODER_H

# include <pthread.h>
# include "dongle.h"

struct	s_compile;

typedef struct s_coder
{
	unsigned long		ticket;
	int					id;
	pthread_t			thread;
	t_dongle			*left;
	t_dongle			*right;
	int					compile_count;
	long				last_compile_start;
	struct s_compile	*compile;
}	t_coder;

void	coder_init(t_coder *coder, int id, struct s_compile *compile);
int		launch_coders(struct s_compile *sim);
void	*work(void *arg);

#endif
