/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   error_handler.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: saincesu <saincesu@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/11 14:14:03 by saincesu          #+#    #+#             */
/*   Updated: 2025/04/20 13:02:06 by saincesu         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philo.h"
#include <stdio.h>

int	error_handling(int ac, char **av, t_main *main)
{
	if (init_input_struct(ac, av, main) == 0)
	{
		printf("%s\n", NUM_ARGS);
		return (0);
	}
	else
	{
		print_args_errors(main, ac);
		if (main->input.num_philo <= 0 || main->input.time_to_die <= 0
			|| main->input.time_to_eat <= 0 || main->input.time_to_sleep <= 0
			|| (ac == 6 && main->input.num_of_times_eat <= 0))
			return (0);
	}
	return (1);
}

int	init_input_struct(int ac, char **av, t_main *main)
{
	if (ac == 5 || ac == 6)
	{
		main->input.num_philo = philo_atoi(av[1]);
		main->input.time_to_die = philo_atoi(av[2]);
		main->input.time_to_eat = philo_atoi(av[3]);
		main->input.time_to_sleep = philo_atoi(av[4]);
		if (ac == 6)
			main->input.num_of_times_eat = philo_atoi(av[5]);
		else
			main->input.num_of_times_eat = -1;
		return (1);
	}
	return (0);
}

void	print_args_errors(t_main *main, int ac)
{
	if (main->input.num_philo <= 0)
		printf("%s\n", ARG1);
	if (main->input.time_to_die <= 0)
		printf("%s\n", ARG2);
	if (main->input.time_to_eat <= 0)
		printf("%s\n", ARG3);
	if (main->input.time_to_sleep <= 0)
		printf("%s\n", ARG4);
	if (ac == 6 && main->input.num_of_times_eat <= 0)
		printf("%s\n", ARG5);
}
