/* ************************************************************************** */
/*                                                                            */
/*                                                       :::      ::::::::    */
/*   main.c                                            :+:      :+:    :+:    */
/*                                                   +:+ +:+         +:+      */
/*   By: harnakam <harnakam@student.42tokyo.jp>    #+#  +:+       +#+         */
/*                                               +#+#+#+#+#+   +#+            */
/*   Created: 2026/11/16 15:12:39 by harnakam         #+#    #+#              */
/*   Updated: 2026/11/17 17:49:46 by harnakam        ###   ########.fr        */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"
#include "simulation.h"

int	main(int argc, char **argv)
{
	int			status;
	t_config	config;

	memset(&config, 0, sizeof(config));
	status = parse_args(argc, argv, &config);
	if (status != VALID)
		return (report_error(status));
	status = simulate(&config);
	if (status != VALID)
		return (report_error(status));
	return (0);
}
