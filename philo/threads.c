/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   threads.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: itlopez- <itlopez-@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/03 20:05:22 by itlopez-          #+#    #+#             */
/*   Updated: 2025/11/10 21:17:13 by itlopez-         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philo.h"

void	start_threads(t_philo *p)
{
	if (p->number_of_philosophers == 1)
	{
		one_philo(p);
		return ;
	}
	if (handle_threads(p))
		return ;
}

void	*philo_routine(void *phi_struct)
{
	t_philosopher	*phi;
	t_philo			*p;

	phi = (t_philosopher *)phi_struct;
	p = phi->philo;
	while (check_end_condition(phi))
	{
		philo_eat(phi);
		ph_print("is sleeping", phi->index, p);
		ph_usleep(p->time_to_sleep, p);
		ph_print("is thinking", phi->index, p);
	}
	return (phi_struct);
}

void	philo_eat(t_philosopher *phi)
{
	t_philo	*p;
	int		second_fork;

	p = phi->philo;
	second_fork = (phi->index + 1) % p->number_of_philosophers;
	if (phi->index % 2 == 0)
		pthread_mutex_lock(&(p->forks[second_fork]));
	pthread_mutex_lock(&(p->forks[phi->index]));
	ph_print("has taken a fork", phi->index, p);
	if (phi->index % 2 != 0)
		pthread_mutex_lock(&(p->forks[second_fork]));
	ph_print("has taken a fork", phi->index, p);
	pthread_mutex_lock(&(p->eat_mutex));
	phi->eating = true;
	phi->last_meal = get_time(p);
	phi->times_eaten++;
	pthread_mutex_unlock(&(p->eat_mutex));
	ph_print("is eating", phi->index, p);
	ph_usleep(p->time_to_eat, p);
	pthread_mutex_lock(&(p->eat_mutex));
	phi->eating = false;
	pthread_mutex_unlock(&(p->eat_mutex));
	pthread_mutex_unlock(&(p->forks[phi->index]));
	pthread_mutex_unlock(&(p->forks[second_fork]));
}

int	check_end_condition(t_philosopher *phi)
{
	t_philo	*p;

	p = phi->philo;
	pthread_mutex_lock(&(p->end_condition_mutex));
	if (phi->end_condition == true)
	{
		pthread_mutex_unlock(&(p->end_condition_mutex));
		return (0);
	}
	pthread_mutex_unlock(&(p->end_condition_mutex));
	return (1);
}
