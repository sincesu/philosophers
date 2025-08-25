/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   routine.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: saincesu <saincesu@student.42kocaeli.co    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/16 11:01:33 by saincesu          #+#    #+#             */
/*   Updated: 2025/08/25 18:37:34 by saincesu         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philo.h"

int	get_simulation_state(t_main *main)
{
	int	state;

	pthread_mutex_lock(&main->dead_mutex);
	state = main->start_flag;
	pthread_mutex_unlock(&main->dead_mutex);
	return (state);
}

void	*routine(void *args)
{
	t_philo	*philo;
	int		i;

	philo = (t_philo *)args;
	i = philo->thread_id;
	while (get_simulation_state(philo->main) != 1)
		;
	pthread_mutex_lock(&philo->main->time_mutex[i]);
	philo->last_eat_time = get_time();
	pthread_mutex_unlock(&philo->main->time_mutex[i]);
	if (philo->id % 2 == 0)
		ft_usleep(1);
	if (philo->main->input.num_of_times_eat > 0)
		routine_2(philo, i);
	else
		routine_3(philo, i);
	return (NULL);
}

int	routine_execute(t_main *main, int i)
{
	philo_eat(main, i);
	if (main->input.num_of_times_eat != main->philo[i].num_of_times_ate)
	{
		if (philo_sleep(main, i) == 0)
			return (0);
		if (philo_think(main, i) == 0)
			return (0);
	}
	return (1);
}

void	*checker(void *args)
{
	t_main	*main;
	int		i;

	main = (t_main *)args;
	i = 0;
	pthread_mutex_lock(&main->dead_mutex);
	main->start_flag = 1;
	main->t0 = get_time();
	pthread_mutex_unlock(&main->dead_mutex);
	if (main->input.num_of_times_eat > 0)
		checker_2(main, i);
	else
		checker_3(main, i);
	return (NULL);
}
