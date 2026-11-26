/* ************************************************************************** */
/*                                                                            */
/*                                                       :::      ::::::::    */
/*   heap.c                                            :+:      :+:    :+:    */
/*                                                   +:+ +:+         +:+      */
/*   By: harnakam <harnakam@student.42tokyo.jp>    #+#  +:+       +#+         */
/*                                               +#+#+#+#+#+   +#+            */
/*   Created: 2026/11/16 15:12:39 by harnakam         #+#    #+#              */
/*   Updated: 2026/11/17 17:49:46 by harnakam        ###   ########.fr        */
/*                                                                            */
/* ************************************************************************** */

#include "compile.h"
#include "scheduler.h"

static int	before(t_coder *a, t_coder *b)
{
	if (a->compile->config.scheduler == CODEXION_EDF
		&& a->last_compile_start != b->last_compile_start)
		return (a->last_compile_start < b->last_compile_start);
	return (a->ticket < b->ticket);
}

void	push(t_dongle *dongle, t_coder *coder)
{
	int	index;

	index = dongle->size++;
	if (index && before(coder, dongle->heap[0]))
	{
		dongle->heap[index] = dongle->heap[0];
		index = 0;
	}
	dongle->heap[index] = coder;
}

void	pop(t_dongle *dongle)
{
	dongle->size--;
	dongle->heap[0] = dongle->heap[dongle->size];
}
