/* ************************************************************************** */
/*                                                                            */
/*                                                       :::      ::::::::    */
/*   validate.c                                        :+:      :+:    :+:    */
/*                                                   +:+ +:+         +:+      */
/*   By: harnakam <harnakam@student.42tokyo.jp>    #+#  +:+       +#+         */
/*                                               +#+#+#+#+#+   +#+            */
/*   Created: 2026/11/16 10:32:59 by harnakam         #+#    #+#              */
/*   Updated: 2026/11/16 15:31:53 by harnakam        ###   ########.fr        */
/*                                                                            */
/* ************************************************************************** */

#include "parse.h"
#include "utils.h"
#include <limits.h>
#include <string.h>

int	validate_arg(int argc, char **argv)
{
	int	status;

	status = validate_argc(argc);
	if (status != VALID)
		return (status);
	return (validate_argv(argv));
}

int	validate_argc(int argc)
{
	if (argc != ARG_COUNT)
		return (ERR_ARGC);
	return (VALID);
}

int	validate_scheduler(const char *str)
{
	if (strcmp(str, "fifo") == 0)
		return (VALID);
	if (strcmp(str, "edf") == 0)
		return (VALID);
	return (ERR_SCHEDULER);
}

int	validate_argv(char **argv)
{
	int	i;

	i = 1;
	while (i < ARG_SCHEDULER)
	{
		if (!isnum(argv[i]))
			return (ERR_CHAR);
		i++;
	}
	if (validate_scheduler(argv[ARG_SCHEDULER]) != VALID)
		return (ERR_SCHEDULER);
	return (VALID);
}

int	validate_overflow(long value, int digit, t_arg kind)
{
	long	max;

	max = LONG_MAX;
	if (kind == ARG_CODERS || kind == ARG_REQUIRED)
		max = INT_MAX;
	if (value > (max - digit) / 10)
		return (ERR_OVERFLOW);
	return (VALID);
}
