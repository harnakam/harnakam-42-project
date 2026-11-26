/* ************************************************************************** */
/*                                                                            */
/*                                                       :::      ::::::::    */
/*   event.c                                           :+:      :+:    :+:    */
/*                                                   +:+ +:+         +:+      */
/*   By: harnakam <harnakam@student.42tokyo.jp>    #+#  +:+       +#+         */
/*                                               +#+#+#+#+#+   +#+            */
/*   Created: 2026/11/16 15:12:39 by harnakam         #+#    #+#              */
/*   Updated: 2026/11/17 17:49:46 by harnakam        ###   ########.fr        */
/*                                                                            */
/* ************************************************************************** */

#include "simulation.h"

static int	number(char *out, long value)
{
	int	length;

	length = 0;
	if (value >= 10)
		length = number(out, value / 10);
	out[length++] = '0' + value % 10;
	return (length);
}

void	event(t_coder *coder, long now, const char *message)
{
	char	line[80];
	int		length;

	length = number(line, now - coder->compile->start_time);
	line[length++] = ' ';
	length += number(line + length, coder->id);
	line[length++] = ' ';
	while (*message)
		line[length++] = *message++;
	line[length++] = '\n';
	write(STDOUT_FILENO, line, length);
}
