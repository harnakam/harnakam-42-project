/* ************************************************************************** */
/*                                                                            */
/*                                                       :::      ::::::::    */
/*   request.c                                         :+:      :+:    :+:    */
/*                                                   +:+ +:+         +:+      */
/*   By: harnakam <harnakam@student.42tokyo.jp>    #+#  +:+       +#+         */
/*                                               +#+#+#+#+#+   +#+            */
/*   Created: 2026/11/16 15:12:39 by harnakam         #+#    #+#              */
/*   Updated: 2026/11/17 17:49:46 by harnakam        ###   ########.fr        */
/*                                                                            */
/* ************************************************************************** */

#include "simulation.h"
#include "scheduler.h"

static long	ready_at(t_coder *c)
{
	if (c->left == c->right || c->left->held || c->right->held
		|| c->left->heap[0] != c || c->right->heap[0] != c)
		return (LONG_MAX);
	if (c->left->available_at > c->right->available_at)
		return (c->left->available_at);
	return (c->right->available_at);
}

static void	reserve_pair(t_coder *c, long now)
{
	pop(c->left);
	pop(c->right);
	c->left->held = 1;
	c->right->held = 1;
	c->last_compile_start = now;
}

int	acquire(t_coder *c)
{
	long	ready;
	long	now;

	c->ticket = c->compile->sequence++;
	push(c->left, c);
	if (c->left != c->right)
		push(c->right, c);
	while (!c->compile->stop && c->compile->remaining)
	{
		ready = ready_at(c);
		now = get_time();
		if (now >= after(c->last_compile_start,
				c->compile->config.time_to_burnout))
			ready = LONG_MAX;
		if (now >= ready)
		{
			reserve_pair(c, now);
			return (1);
		}
		wait_until(c->compile, ready);
	}
	return (0);
}

void	release_pair(t_coder *c)
{
	long	ready;

	ready = after(get_time(), c->compile->config.dongle_cooldown);
	c->left->available_at = ready;
	c->right->available_at = ready;
	c->left->held = 0;
	c->right->held = 0;
	pthread_cond_broadcast(&c->compile->changed);
}
