/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: saincesu <saincesu@student.42kocaeli.co    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/11 14:16:47 by saincesu          #+#    #+#             */
/*   Updated: 2025/08/25 18:42:03 by saincesu         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philo.h"
#include <stdio.h>
#include <stdlib.h>

void	just_one_philo(t_main *main)
{
	long long	now;

	main->t0 = get_time();
	now = delta_time(main->t0);
	printf("%lld %d %s\n", now, 1, FORK);
	ft_usleep(main->input.time_to_die);
	now = delta_time(main->t0);
	printf("%lld %d %s\n", now, 1, DIED);
	philo_free(main);
}

int	create_info(int ac, char**av, t_main *main)
{
	int	i;

	i = 0;
	main->time_mutex = NULL;
	if (error_handling(ac, av, main) == 0)
		return (1);
	if (create_philos(main) == 0)
		return (1);
	i = create_forks(main);
	if (i == 2 || i == 3)
	{
		philo_free(main);
		return (1);
	}
	if (main->input.num_philo == 1)
	{
		just_one_philo(main);
		return (2);
	}
	return (0);
}

int	main(int ac, char **av)
{
	t_main	main;
	int		i;

	i = create_info(ac, av, &main);
	if (i == 1 || i == 2)
		return (1);
	if (create_threads(&main) == 0)
	{
		destroy_threads(&main);
		philo_free(&main);
		return (1);
	}
	if (destroy_threads(&main) == 0)
		return (1);
	philo_free(&main);
	return (0);
}
