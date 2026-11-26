/* ************************************************************************** */
/*                                                                            */
/*                                                       :::      ::::::::    */
/*   simulation.h                                      :+:      :+:    :+:    */
/*                                                   +:+ +:+         +:+      */
/*   By: harnakam <harnakam@student.42tokyo.jp>    #+#  +:+       +#+         */
/*                                               +#+#+#+#+#+   +#+            */
/*   Created: 2026/11/16 15:12:39 by harnakam         #+#    #+#              */
/*   Updated: 2026/11/17 17:49:46 by harnakam        ###   ########.fr        */
/*                                                                            */
/* ************************************************************************** */

#ifndef SIMULATION_H
# define SIMULATION_H

# include "compile.h"

int		simulate(t_config *config);
int		start_threads(t_compile *sim);
long	after(long now, long delay);
void	wait_until(t_compile *sim, long end);
int		pause_phase(t_compile *sim, long end);
void	event(t_coder *coder, long now, const char *message);

#endif
