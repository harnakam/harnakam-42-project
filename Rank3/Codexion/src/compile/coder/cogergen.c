/* ************************************************************************** */
/*                                                                            */
/*                                                       :::      ::::::::    */
/*   cogergen.c                                        :+:      :+:    :+:    */
/*                                                   +:+ +:+         +:+      */
/*   By: harnakam <harnakam@student.42tokyo.jp>    #+#  +:+       +#+         */
/*                                               +#+#+#+#+#+   +#+            */
/*   Created: 2026/11/16 15:12:39 by harnakam         #+#    #+#              */
/*   Updated: 2026/11/17 17:49:46 by harnakam        ###   ########.fr        */
/*                                                                            */
/* ************************************************************************** */

#include "compile.h"

void	coder_init(t_coder *coder, int id, struct s_compile *compile)
{
	coder->id = id;
	coder->left = NULL;
	coder->right = NULL;
	coder->compile_count = 0;
	coder->last_compile_start = 0;
	coder->compile = compile;
}

int	launch_coders(t_compile *s)
{
	int	i;
	int	n;

	i = 0;
	n = s->config.number_of_coders;
	while (i < n)
	{
		memset(&s->dongles[i], 0, sizeof(t_dongle));
		coder_init(&s->coders[i], i + 1, s);
		s->coders[i].left = &s->dongles[i];
		s->coders[i].right = &s->dongles[(i + 1) % n];
		if (pthread_create(&s->coders[i].thread, NULL, work, &s->coders[i]))
			break ;
		i++;
	}
	return (i);
}
