/* ************************************************************************** */
/*                                                                            */
/*                                                       :::      ::::::::    */
/*   parse.c                                           :+:      :+:    :+:    */
/*                                                   +:+ +:+         +:+      */
/*   By: harnakam <harnakam@student.42tokyo.jp>    #+#  +:+       +#+         */
/*                                               +#+#+#+#+#+   +#+            */
/*   Created: 2026/11/16 15:36:37 by harnakam         #+#    #+#              */
/*   Updated: 2026/11/16 15:36:37 by harnakam        ###   ########.fr        */
/*                                                                            */
/* ************************************************************************** */

#include "parse.h"
#include "codexion.h"

int	parse_args(int argc, char **argv, t_config *config)
{
	long	value;
	int		i;
	int		status;

	status = validate_arg(argc, argv);
	if (status != VALID)
		return (status);
	i = ARG_CODERS;
	while (i < ARG_SCHEDULER)
	{
		status = convert_number(argv[i], i, &value);
		if (status != VALID)
			return (status);
		status = validate_range(value, i);
		if (status != VALID)
			return (status);
		status = ingest_arg(config, i, value);
		if (status != VALID)
			return (status);
		i++;
	}
	return (ingest_scheduler(config, argv[ARG_SCHEDULER]));
}
