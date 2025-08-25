/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   fork_handler.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: saincesu <saincesu@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/11 14:15:22 by saincesu          #+#    #+#             */
/*   Updated: 2025/04/20 13:02:09 by saincesu         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philo.h"
#include <stdlib.h>

int	create_forks(t_main *main)
{
	int	i;

	main->forks = malloc(sizeof(pthread_mutex_t) * main->input.num_philo);
	if (main->forks == NULL)
		return (2);
	i = 0;
	while (i < main->input.num_philo)
	{
		if (pthread_mutex_init(&main->forks[i], NULL) != 0)
			return (3);
		i++;
	}
	return (1);
}

int	drop_forks(t_main *main, int i)
{
	if (pthread_mutex_unlock(&main->forks[main->philo[i].fork.left]))
		return (0);
	if (pthread_mutex_unlock(&main->forks[main->philo[i].fork.right]))
		return (0);
	pthread_mutex_lock(&main->dead_mutex);
	main->philo[i].num_of_times_ate++;
	pthread_mutex_unlock(&main->dead_mutex);
	return (1);
}
