/* ************************************************************************** */
/*                                                                            */
/*                                                       :::      ::::::::    */
/*   error.c                                         :+:      :+:    :+:    */
/*                                                   +:+ +:+         +:+      */
/*   By: harnakam <harnakam@student.42tokyo.jp>    #+#  +:+       +#+         */
/*                                               +#+#+#+#+#+   +#+            */
/*   Created: 2026/11/16 15:32:24 by harnakam         #+#    #+#              */
/*   Updated: 2026/11/17 16:48:39 by harnakam        ###   ########.fr        */
/*                                                                            */
/* ************************************************************************** */

#include "error.h"
#include <stdio.h>

const char	*validation_error(int status)
{
	if (status == ERR_ARGC)
		return (EMSG_ARGC);
	if (status == ERR_CHAR)
		return (EMSG_CHAR);
	if (status == ERR_LENGTH)
		return (EMSG_LENGTH);
	if (status == ERR_OVERFLOW)
		return (EMSG_OVERFLOW);
	if (status == ERR_SCHEDULER)
		return (EMSG_SCHEDULER);
	if (status == ERR_ARG_KIND)
		return (EMSG_ARG_KIND);
	if (status == ERR_RANGE)
		return (EMSG_RANGE);
	return (EMSG_UNKNOWN);
}

int	report_error(int status)
{
	if (status == ERR_MEMORY)
		fprintf(stderr, "Error: %s\n", EMSG_MEMORY);
	else if (status == ERR_MUTEX)
		fprintf(stderr, "Error: %s\n", EMSG_MUTEX);
	else if (status == ERR_CONDITION)
		fprintf(stderr, "Error: %s\n", EMSG_CONDITION);
	else if (status == ERR_THREAD)
		fprintf(stderr, "Error: %s\n", EMSG_THREAD);
	else
	{
		fprintf(stderr, "Error: %s\n", validation_error(status));
		fprintf(stderr, "Usage: ./codexion coders burnout compile ");
		fprintf(stderr, "debug refactor required cooldown fifo|edf\n");
		fprintf(stderr, "Example: ./codexion 4 2000 200 200 200 5 50 edf\n");
	}
	return (1);
}
