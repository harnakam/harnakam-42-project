/* ************************************************************************** */
/*                                                                            */
/*                                                       :::      ::::::::    */
/*   etype.h                                           :+:      :+:    :+:    */
/*                                                   +:+ +:+         +:+      */
/*   By: harnakam <harnakam@student.42tokyo.jp>    #+#  +:+       +#+         */
/*                                               +#+#+#+#+#+   +#+            */
/*   Created: 2026/11/16 10:15:24 by harnakam         #+#    #+#              */
/*   Updated: 2026/11/16 15:37:22 by harnakam        ###   ########.fr        */
/*                                                                            */
/* ************************************************************************** */

#ifndef ETYPE_H
# define ETYPE_H

typedef enum e_validation
{
	VALID = 0,
	ERR_ARGC,
	ERR_CHAR,
	ERR_LENGTH,
	ERR_OVERFLOW,
	ERR_SCHEDULER,
	ERR_ARG_KIND,
	ERR_RANGE,
	ERR_MEMORY,
	ERR_MUTEX,
	ERR_CONDITION,
	ERR_THREAD
}	t_validation;

#endif
