/* ************************************************************************** */
/*                                                                            */
/*                                                       :::      ::::::::    */
/*   scheduler.h                                       :+:      :+:    :+:    */
/*                                                   +:+ +:+         +:+      */
/*   By: harnakam <harnakam@student.42tokyo.jp>    #+#  +:+       +#+         */
/*                                               +#+#+#+#+#+   +#+            */
/*   Created: 2026/11/16 15:12:39 by harnakam         #+#    #+#              */
/*   Updated: 2026/11/17 17:49:46 by harnakam        ###   ########.fr        */
/*                                                                            */
/* ************************************************************************** */

#ifndef SCHEDULER_H
# define SCHEDULER_H

# include "coder.h"

void	push(t_dongle *dongle, t_coder *coder);
void	pop(t_dongle *dongle);

#endif
