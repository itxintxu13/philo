/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parsing.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: itlopez- <itlopez-@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/03 20:05:05 by itlopez-          #+#    #+#             */
/*   Updated: 2025/11/10 21:34:25 by itlopez-         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philo.h"

int	parsing(t_philo	*p, int argc, char **argv)
{
	if (!check_args(p, argv))
		return (0);
	if (!initiate_args(p, argc, argv))
		return (0);
	if (!initiate_struct_phi(p))
		return (0);
	if (!initiate_forks(p))
		return (0);
	if (!initiate_mutexes(p))
		return (0);
	return (1);
}

int	check_args(t_philo	*p, char **argv)
{
	int	i;
	int	x;

	i = 1;
	while (argv[i])
	{
		x = 0;
		if (argv[i][x] == '+')
			x++;
		while (argv[i][x])
		{
			if (!('0' <= argv[i][x] && argv[i][x] <= '9'))
			{
				ph_error("Non-number character", p);
				return (0);
			}
			x++;
		}
		i++;
	}
	return (1);
}

int	initiate_args(t_philo *p, int argc, char **argv)
{
	p->number_of_philosophers = ft_atoi(argv[1]);
	p->time_to_die = (long)ft_atoi(argv[2]);
	p->time_to_eat = (long)ft_atoi(argv[3]);
	p->time_to_sleep = (long)ft_atoi(argv[4]);
	if (argc == 6)
		p->number_of_times_each_philosopher_must_eat = ft_atoi(argv[5]);
	if (p->number_of_philosophers < 0 || p->time_to_die < 1 || \
	p->time_to_eat < 1 || p->time_to_sleep < 1 || (argc == 6 && \
	p->number_of_times_each_philosopher_must_eat < 0))
	{
		ph_error("Arguments must be non-zero positive numbers", p);
		return (0);
	}
	if (p->number_of_philosophers == 0)
	{
		p->silent_mode = true;
		return (1);
	}
	if (argc == 6 && p->number_of_times_each_philosopher_must_eat == 0)
		p->silent_mode = true;
	return (1);
}

int	initiate_struct_phi(t_philo	*p)
{
	int	i;

	i = 0;
	p->phi = ft_calloc(p->number_of_philosophers, sizeof(t_philosopher));
	if (!p->phi)
	{
		ph_error("Cannot allocate memory for t_philosopher\n", p);
		return (0);
	}
	while (i < p->number_of_philosophers)
	{
		p->phi[i].index = i;
		p->phi[i].philo = p;
		p->phi[i].last_meal = get_time(p);
		i++;
	}
	return (1);
}

int	initiate_forks(t_philo	*p)
{
	int	i;
	int	x;

	i = 0;
	x = 0;
	p->forks = ft_calloc(p->number_of_philosophers, sizeof(pthread_mutex_t));
	if (!p->forks)
	{
		ph_error("Cannot allocate memory for p->forks\n", p);
		return (0);
	}
	while (i < p->number_of_philosophers)
	{
		if (pthread_mutex_init(&(p->forks[i]), NULL))
		{
			while (x < i)
				pthread_mutex_destroy(&(p->forks[x++]));
			free(p->forks);
			ph_error("Failed to initiate forks\n", p);
			return (0);
		}
		i++;
	}
	return (1);
}
