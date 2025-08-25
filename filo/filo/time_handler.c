/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   time_handler.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: saincesu <saincesu@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/15 19:17:16 by saincesu          #+#    #+#             */
/*   Updated: 2025/04/20 13:02:29 by saincesu         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philo.h"
#include <sys/time.h>
#include <unistd.h>

long long	get_time(void)
{
	struct timeval	time;

	gettimeofday(&time, NULL);
	return ((time.tv_sec * 1000LL) + (time.tv_usec * 0.001));
}

long long	delta_time(long long time)
{
	return (get_time() - time);
}

void	ft_usleep(long long time)
{
	long long	start;

	start = get_time() + time;
	while (get_time() < start)
	{
		usleep(100);
	}
}
