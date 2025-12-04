/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: itlopez- <itlopez-@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/03 20:04:27 by itlopez-          #+#    #+#             */
/*   Updated: 2025/11/10 21:29:40 by itlopez-         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philo.h"

int	main(int argc, char **argv)
{
	t_philo	*p;

	if (argc != 5 && argc != 6)
		return (printf("Error: Invalid argument number\n"), 1);
	p = ft_calloc(1, sizeof(t_philo));
	if (!p)
		return (printf("Error: Cannot allocate memory for t_philo\n"), 1);
	if (!parsing(p, argc, argv))
		return (1);
	if (p->silent_mode)
	{
		free_memory(p);
		return (0);
	}
	start_threads(p);
	free_memory(p);
	return (0);
}
