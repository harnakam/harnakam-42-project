/* ************************************************************************** */
/*                                                                            */
/*                                                       :::      ::::::::    */
/*   convert.c                                         :+:      :+:    :+:    */
/*                                                   +:+ +:+         +:+      */
/*   By: harnakam <harnakam@student.42tokyo.jp>    #+#  +:+       +#+         */
/*                                               +#+#+#+#+#+   +#+            */
/*   Created: 2026/11/16 15:32:24 by harnakam         #+#    #+#              */
/*   Updated: 2026/11/17 16:48:39 by harnakam        ###   ########.fr        */
/*                                                                            */
/* ************************************************************************** */

#include "parse.h"

int	convert_number(const char *str, t_arg kind, long *result)
{
	long	value;
	int		digit;

	value = 0;
	while (*str)
	{
		digit = *str - '0';
		if (validate_overflow(value, digit, kind) != VALID)
			return (ERR_OVERFLOW);
		value = value * 10 + digit;
		str++;
	}
	*result = value;
	return (VALID);
}

int	validate_range(long value, t_arg kind)
{
	if (kind == ARG_CODERS && value == 0)
		return (ERR_RANGE);
	return (VALID);
}
