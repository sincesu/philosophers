/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   philo_utils.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: saincesu <saincesu@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/14 19:54:54 by saincesu          #+#    #+#             */
/*   Updated: 2025/04/20 13:02:18 by saincesu         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philo.h"

void	routine_2(t_philo *philo, int i)
{
	while (1)
	{
		pthread_mutex_lock(&philo->main->dead_mutex);
		if (philo->main->philo_dead || philo->num_of_times_ate
			>= philo->main->input.num_of_times_eat)
		{
			pthread_mutex_unlock(&philo->main->dead_mutex);
			break ;
		}
		pthread_mutex_unlock(&philo->main->dead_mutex);
		if (routine_execute(philo->main, i) == 0)
			break ;
	}
}

void	routine_3(t_philo *philo, int i)
{
	while (1)
	{
		pthread_mutex_lock(&philo->main->dead_mutex);
		if (philo->main->philo_dead)
		{
			pthread_mutex_unlock(&philo->main->dead_mutex);
			break ;
		}
		pthread_mutex_unlock(&philo->main->dead_mutex);
		if (routine_execute(philo->main, i) == 0)
			break ;
	}
}

void	checker_3(t_main *main, int i)
{
	while (1)
	{
		pthread_mutex_lock(&main->dead_mutex);
		if (main->philo_dead)
		{
			pthread_mutex_unlock(&main->dead_mutex);
			break ;
		}
		pthread_mutex_unlock(&main->dead_mutex);
		if (philo_is_dead(main, i) == 1)
		{
			break ;
		}
		i++;
		if (i == main->input.num_philo)
			i = 0;
	}
}

void	checker_2(t_main *main, int i)
{
	while (1)
	{
		pthread_mutex_lock(&main->dead_mutex);
		if (main->input.num_of_times_eat <= main->philo[i].num_of_times_ate
			|| main->philo_dead)
		{
			pthread_mutex_unlock(&main->dead_mutex);
			break ;
		}
		pthread_mutex_unlock(&main->dead_mutex);
		if (philo_is_dead(main, i) == 1)
		{
			break ;
		}
		i++;
		if (i == main->input.num_philo)
			i = 0;
	}
}

int	philo_atoi(char *str)
{
	int	i;
	int	sign;
	int	res;

	i = 0;
	sign = 1;
	res = 0;
	while ((str[i] >= 9 && str[i] <= 13) || str[i] == ' ')
		i++;
	if (str[i] == '-' || str[i] == '+')
	{
		if (str[i] == '-')
			sign = -1;
		i++;
	}
	while (str[i])
	{
		if (str[i] >= '0' && str[i] <= '9')
			res = (res * 10) + (str[i++] - '0');
		else
			return (-1);
	}
	return (sign * res);
}
