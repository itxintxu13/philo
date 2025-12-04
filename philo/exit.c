/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   exit.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: itlopez- <itlopez-@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/03 19:55:08 by itlopez-          #+#    #+#             */
/*   Updated: 2025/11/10 21:28:21 by itlopez-         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philo.h"

void	ph_error(char *str, t_philo *p)
{
	size_t	len;

	len = 0;
	if (str)
	{
		len = strlen(str);
		if (len > 0 && str[len - 1] == '\n')
			printf("Error: %s", str);
		else
			printf("Error: %s\n", str);
	}
	free_memory(p);
}

void	free_memory(t_philo *p)
{
	int	i;

	i = 0;
	if (p->forks)
	{
		while (i < p->number_of_philosophers)
			pthread_mutex_destroy(&(p->forks[i++]));
		free(p->forks);
	}
	if (p->write_mutex_initialized)
		pthread_mutex_destroy(&(p->write_mutex));
	if (p->eat_mutex_initialized)
		pthread_mutex_destroy(&(p->eat_mutex));
	if (p->end_condition_mutex_initialized)
		pthread_mutex_destroy(&(p->end_condition_mutex));
	if (p->phi)
		free(p->phi);
	if (p)
		free(p);
}
