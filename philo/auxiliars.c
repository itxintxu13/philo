/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   auxiliars.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: itlopez- <itlopez-@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/03 20:03:41 by itlopez-          #+#    #+#             */
/*   Updated: 2025/11/10 21:24:56 by itlopez-         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philo.h"

long	get_time(t_philo *p)
{
	struct timeval	tv;

	if (gettimeofday(&tv, NULL))
	{
		ph_error("Couldn't get_time", p);
		return (0);
	}
	return ((tv.tv_sec * (long)1000) + (tv.tv_usec / 1000));
}

void	ph_print(char *str, int i, t_philo *p)
{
	pthread_mutex_lock(&(p->write_mutex));
	if (!ft_strncmp(str, "died", 5))
		printf("%lu %i %s\n", get_time(p) - p->initial_time, i + 1, str);
	else if (check_end_condition(&(p->phi[i])))
		printf("%lu %i %s\n", get_time(p) - p->initial_time, i + 1, str);
	pthread_mutex_unlock(&(p->write_mutex));
}

void	ph_usleep(long time, t_philo *p)
{
	long	start;

	start = get_time(p);
	while ((get_time(p) - start) < time)
		usleep(time / 10);
}
