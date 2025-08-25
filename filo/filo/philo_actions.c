/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   philo_actions.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: saincesu <saincesu@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/16 11:10:04 by saincesu          #+#    #+#             */
/*   Updated: 2025/04/20 13:02:13 by saincesu         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philo.h"
#include <stdio.h>

int	philo_is_dead(t_main *main, int i)
{
	int	time;

	pthread_mutex_lock(&main->time_mutex[i]);
	time = delta_time(main->philo[i].last_eat_time);
	pthread_mutex_unlock(&main->time_mutex[i]);
	if (time > main->input.time_to_die)
	{
		philo_print(main, main->philo[i].id, DIED);
		pthread_mutex_lock(&main->dead_mutex);
		main->philo_dead = 1;
		pthread_mutex_unlock(&main->dead_mutex);
		return (1);
	}
	return (0);
}

int	philo_sleep(t_main *main, int i)
{
	if (philo_print(main, main->philo[i].id, SLEEP) == 0)
		return (0);
	ft_usleep(main->input.time_to_sleep);
	return (1);
}

int	philo_think(t_main *main, int i)
{
	int	input_die;
	int	input_eat;
	int	input_sleep;

	input_die = main->input.time_to_die;
	input_eat = main->input.time_to_eat;
	input_sleep = main->input.time_to_sleep;
	if (philo_print(main, main->philo[i].id, THINK) == 0)
		return (0);
	if ((input_die - (input_eat + input_sleep)) / 2 > 0)
		ft_usleep((input_die - input_eat - input_sleep) / 2);
	return (1);
}

void	philo_eat(t_main *main, int i)
{
	if (main->philo[i].id % 2 == 0)
	{
		pthread_mutex_lock(&main->forks[main->philo[i].fork.left]);
		philo_print(main, main->philo[i].id, FORK);
		pthread_mutex_lock(&main->forks[main->philo[i].fork.right]);
		philo_print(main, main->philo[i].id, FORK2);
		philo_print(main, main->philo[i].id, EAT);
	}
	else
	{
		pthread_mutex_lock(&main->forks[main->philo[i].fork.right]);
		philo_print(main, main->philo[i].id, FORK2);
		pthread_mutex_lock(&main->forks[main->philo[i].fork.left]);
		philo_print(main, main->philo[i].id, FORK);
		philo_print(main, main->philo[i].id, EAT);
	}
	pthread_mutex_lock(&main->time_mutex[i]);
	main->philo[i].last_eat_time = get_time();
	pthread_mutex_unlock(&main->time_mutex[i]);
	ft_usleep(main->input.time_to_eat);
	drop_forks(main, i);
}

int	philo_print(t_main *main, int id, char *stat)
{
	long long	now;

	now = delta_time(main->t0);
	pthread_mutex_lock(&main->dead_mutex);
	if (main->philo_dead == 1)
	{
		pthread_mutex_unlock(&main->dead_mutex);
		return (0);
	}
	else
		printf("%lld %d %s\n", now, id, stat);
	pthread_mutex_unlock(&main->dead_mutex);
	return (1);
}
