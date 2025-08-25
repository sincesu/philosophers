/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   thread_handler.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: saincesu <saincesu@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/15 19:15:30 by saincesu          #+#    #+#             */
/*   Updated: 2025/04/20 13:02:25 by saincesu         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philo.h"
#include <stdlib.h>

int	mini_create_threads(t_main *main)
{
	if (pthread_mutex_init(&main->dead_mutex, NULL) != 0)
		return (0);
	pthread_mutex_lock(&main->dead_mutex);
	main->philo_dead = 0;
	main->start_flag = 0;
	pthread_mutex_unlock(&main->dead_mutex);
	main->time_mutex = malloc(sizeof(pthread_mutex_t) * main->input.num_philo);
	if (main->time_mutex == NULL)
		return (0);
	return (1);
}

int	create_threads(t_main *main)
{
	int	i;

	i = 0;
	if (mini_create_threads(main) == 0)
		return (0);
	while (i < main->input.num_philo)
	{
		if (pthread_mutex_init(&main->time_mutex[i], NULL) != 0)
			return (0);
		i++;
	}
	i = 0;
	while (i < main->input.num_philo)
	{
		main->philo[i].main = main;
		main->philo[i].thread_id = i;
		main->philo[i].last_eat_time = get_time();
		if (pthread_create(&main->philo[i].thread,
				NULL, &routine, (void *) &main->philo[i]) != 0)
			return (0);
		i++;
	}
	if (pthread_create(&main->orchestrator, NULL, &checker, (void *) main) != 0)
		return (0);
	return (join_threads(main));
}

int	join_threads(t_main *main)
{
	int	i;

	i = 0;
	while (i < main->input.num_philo)
	{
		if (pthread_join(main->philo[i].thread, NULL) != 0)
			return (0);
		i++;
	}
	if (pthread_join(main->orchestrator, NULL) != 0)
		return (0);
	return (1);
}

int	mini_destroy_threads(t_main *main)
{
	int	i;

	i = 0;
	while (i < main->input.num_philo)
	{
		pthread_mutex_destroy(&main->forks[i]);
		i++;
	}
	return (1);
}

int	destroy_threads(t_main *main)
{
	int	i;

	i = 0;
	while (i < main->input.num_philo)
	{
		pthread_mutex_destroy(&main->forks[i]);
		i++;
	}
	i = 0;
	while (i < main->input.num_philo)
	{
		pthread_mutex_destroy(&main->time_mutex[i]);
		i++;
	}
	pthread_mutex_destroy(&main->dead_mutex);
	return (1);
}
