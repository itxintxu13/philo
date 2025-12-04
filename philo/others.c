/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   others.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: itlopez- <itlopez-@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/03 20:04:57 by itlopez-          #+#    #+#             */
/*   Updated: 2025/11/04 17:42:01 by itlopez-         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philo.h"

void	one_philo(t_philo *p)
{
	if (pthread_create(&(p->checker_th), NULL, \
	&checker_routine, p) != 0)
		ph_error("Failed to create watcher thread", p);
	if (pthread_create(&(p->phi[0].th), NULL, \
	&one_philo_routine, &(p->phi[0])))
		ph_error("Failed to create thread", p);
	if (pthread_join(p->checker_th, NULL))
		ph_error("Failed to join thread", p);
	if (pthread_join(p->phi[0].th, NULL))
		ph_error("Failed to join thread", p);
}

void	*one_philo_routine(void *phi_struct)
{
	t_philosopher	*phi;
	t_philo			*p;

	phi = (t_philosopher *)phi_struct;
	p = phi->philo;
	phi->last_meal = get_time(p);
	pthread_mutex_lock(&(p->forks[phi->index]));
	ph_print("has taken a fork", phi->index, p);
	pthread_mutex_unlock(&(p->forks[phi->index]));
	while (check_end_condition(phi))
		ph_usleep(0, p);
	return (phi_struct);
}

void	*ft_calloc(size_t count, size_t size)
{
	void	*str;
	size_t	i;

	i = 0;
	str = malloc(count * size);
	if (!str)
		return (NULL);
	while (i < count * size)
		((unsigned char *)str)[i++] = 0;
	return (str);
}

int	ft_atoi(const char *str)
{
	int	a;
	int	b;

	a = 1;
	b = 0;
	while (*str == ' ' || *str == '\t' || *str == '\n'
		|| *str == '\v' || *str == '\f' || *str == '\r')
		str++;
	if (*str == '-' || *str == '+')
	{
		if (*str == '-')
			a *= -1;
		str++;
	}
	while ('0' <= *str && *str <= '9')
	{
		b = 10 * b + (*str - '0');
		str++;
	}
	return (b * a);
}

int	ft_strncmp(const char *str1, const char *str2, size_t n)
{
	size_t	i;

	i = 0;
	while (i < n && (str1[i] != '\0' || str2[i] != '\0'))
	{
		if (str1[i] != str2[i])
			return ((unsigned char)str1[i] - (unsigned char)str2[i]);
		i++;
	}
	return (0);
}
