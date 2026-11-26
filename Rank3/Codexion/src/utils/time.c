/* ************************************************************************** */
/*                                                                            */
/*                                                       :::      ::::::::    */
/*   time.c                                            :+:      :+:    :+:    */
/*                                                   +:+ +:+         +:+      */
/*   By: harnakam <harnakam@student.42tokyo.jp>    #+#  +:+       +#+         */
/*                                               +#+#+#+#+#+   +#+            */
/*   Created: 2026/11/23 12:55:44 by harnakam         #+#    #+#              */
/*   Updated: 2026/11/23 12:55:44 by harnakam        ###   ########.fr        */
/*                                                                            */
/* ************************************************************************** */

#include <time.h>

// struct timespec
// {
// 	time_t	tv_sec;
// 	long	tv_nsec;
// };

// 12.5sec
// ->  ts.tv_sec  = 12;
//     ts.tv_nsec = 500000000;

long	get_time(void)
{
	struct timespec	timer;

	clock_gettime(CLOCK_MONOTONIC, &timer);
	return (timer.tv_sec * 1000L + timer.tv_nsec / 1000000L);
}
