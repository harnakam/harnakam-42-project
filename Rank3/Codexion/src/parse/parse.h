/* ************************************************************************** */
/*                                                                            */
/*                                                       :::      ::::::::    */
/*   parse.h                                           :+:      :+:    :+:    */
/*                                                   +:+ +:+         +:+      */
/*   By: harnakam <harnakam@student.42tokyo.jp>    #+#  +:+       +#+         */
/*                                               +#+#+#+#+#+   +#+            */
/*   Created: 2026/11/16 10:15:24 by harnakam         #+#    #+#              */
/*   Updated: 2026/11/16 15:37:22 by harnakam        ###   ########.fr        */
/*                                                                            */
/* ************************************************************************** */

#ifndef PARSE_H
# define PARSE_H

# include "error.h"

typedef enum e_arg
{
	ARG_PROGRAM,
	ARG_CODERS,
	ARG_BURNOUT,
	ARG_COMPILE,
	ARG_DEBUG,
	ARG_REFACTOR,
	ARG_REQUIRED,
	ARG_COOLDOWN,
	ARG_SCHEDULER,
	ARG_COUNT
}	t_arg;

int	validate_arg(int argc, char **argv);
int	validate_argc(int argc);
int	validate_scheduler(const char *str);
int	validate_argv(char **argv);
int	validate_overflow(long value, int digit, t_arg kind);
int	validate_range(long value, t_arg kind);
int	convert_number(const char *str, t_arg kind, long *result);

#endif
