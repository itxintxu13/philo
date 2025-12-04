/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parsing_utils.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: itlopez- <itlopez-@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/10 21:08:58 by itlopez-          #+#    #+#             */
/*   Updated: 2025/11/10 21:09:06 by itlopez-         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philo.h"

int	initiate_mutexes(t_philo *p)
{
	if (pthread_mutex_init(&(p->write_mutex), NULL))
	{
		ph_error("Cannot initiate write_mutex\n", p);
		return (0);
	}
	p->write_mutex_initialized = true;
	if (pthread_mutex_init(&(p->eat_mutex), NULL))
	{
		ph_error("Cannot initiate eat_mutex\n", p);
		return (0);
	}
	p->eat_mutex_initialized = true;
	if (pthread_mutex_init(&(p->end_condition_mutex), NULL))
	{
		ph_error("Cannot initiate end_condition_mutex\n", p);
		return (0);
	}
	p->end_condition_mutex_initialized = true;
	p->initial_time = get_time(p);
	return (1);
}
