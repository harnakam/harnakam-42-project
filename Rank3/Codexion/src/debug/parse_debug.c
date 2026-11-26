/* ************************************************************************** */
/*                                                                            */
/*                                                       :::      ::::::::    */
/*   parse_debug.c                                     :+:      :+:    :+:    */
/*                                                   +:+ +:+         +:+      */
/*   By: harnakam <harnakam@student.42tokyo.jp>    #+#  +:+       +#+         */
/*                                               +#+#+#+#+#+   +#+            */
/*   Created: 2026/11/16 15:12:39 by harnakam         #+#    #+#              */
/*   Updated: 2026/11/17 17:49:46 by harnakam        ###   ########.fr        */
/*                                                                            */
/* ************************************************************************** */

#include "debug.h"

void	debug_parse(int status, const t_config *config)
{
	if (status == VALID)
		printf("[DEBUG] status: %d (OK)\n", status);
	else
		printf("[DEBUG] status: %d (%s)\n", status, validation_error(status));
	printf("Coders: %d\n", config->number_of_coders);
	printf("Burnout: %ld\n", config->time_to_burnout);
	printf("Compile: %ld\n", config->time_to_compile);
	printf("Debug: %ld\n", config->time_to_debug);
	printf("Refactor: %ld\n", config->time_to_refactor);
	printf("Required: %d\n", config->number_of_compiles_required);
	printf("Cooldown: %ld\n", config->dongle_cooldown);
	printf("Scheduler: %d\n", config->scheduler);
	if (status == VALID)
		printf("[PARSE] OK\n");
	else
		printf("[PARSE] FAILED\n");
}
