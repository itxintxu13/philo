/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   threads_utils.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: itlopez- <itlopez-@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/04 18:50:00 by itlopez-          #+#    #+#             */
/*   Updated: 2025/11/04 20:10:28 by itlopez-         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philo.h"

static int	create_checker(t_philo *p)
{
	if (pthread_create(&(p->checker_th), NULL,
			&checker_routine, p) != 0)
	{
		ph_error("Failed to create watcher thread", p);
		return (1);
	}
	return (0);
}

static int	create_philosophers(t_philo *p)
{
	int	i;

	i = -1;
	while (++i < p->number_of_philosophers)
	{
		if (pthread_create(&(p->phi[i].th), NULL,
				&philo_routine, &(p->phi[i])) != 0)
		{
			ph_error("Failed to create thread", p);
			return (1);
		}
		ph_usleep(1, p);
	}
	return (0);
}

static int	join_checker(t_philo *p)
{
	if (pthread_join(p->checker_th, NULL) != 0)
	{
		ph_error("Failed to join thread", p);
		return (1);
	}
	return (0);
}

static int	join_philosophers(t_philo *p)
{
	int	i;

	i = -1;
	while (++i < p->number_of_philosophers)
	{
		if (pthread_join(p->phi[i].th, NULL) != 0)
		{
			ph_error("Failed to join thread", p);
			return (1);
		}
	}
	return (0);
}

int	handle_threads(t_philo *p)
{
	if (create_checker(p) != 0)
		return (1);
	if (create_philosophers(p) != 0)
		return (1);
	if (join_checker(p) != 0)
		return (1);
	if (join_philosophers(p) != 0)
		return (1);
	return (0);
}
