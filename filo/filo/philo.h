/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   philo.h                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: saincesu <saincesu@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/15 19:10:40 by saincesu          #+#    #+#             */
/*   Updated: 2025/04/20 13:02:23 by saincesu         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef PHILO_H
# define PHILO_H

# include <pthread.h>
# define NUM_ARGS "ERROR: The number of arguments must be 5 or 6"
# define ARG1 "ERROR: There is a mistake in number of philosophers"
# define ARG2 "ERROR: There is a mistake in time to die"
# define ARG3 "ERROR: There is a mistake in time to eat"
# define ARG4 "ERROR: There is a mistake in time to sleep"
# define ARG5 "ERROR: There is a mistake in number of times each \
philosopher must eat"
# define EAT "is eating"
# define SLEEP "is sleeping"
# define THINK "is thinking"
# define FORK "has taken a fork"
# define FORK2 "has taken a fork"
# define DIED "died"

typedef struct s_input
{
	int	num_philo;
	int	time_to_die;
	int	time_to_eat;
	int	time_to_sleep;
	int	num_of_times_eat;
}	t_input;

typedef struct s_fork
{
	int	left;
	int	right;
}	t_fork;

typedef struct s_philo
{
	int				id;
	int				thread_id;
	int				num_of_times_ate;
	long long		last_eat_time;
	t_fork			fork;
	pthread_t		thread;
	struct s_main	*main;
}	t_philo;

typedef struct s_main
{
	int				start_flag;
	int				philo_dead;
	long long		t0;
	t_input			input;
	t_philo			*philo;
	pthread_t		orchestrator;
	pthread_mutex_t	*forks;
	pthread_mutex_t	*time_mutex;
	pthread_mutex_t	dead_mutex;
}	t_main;

int			error_handling(int ac, char **av, t_main *main);
int			philo_atoi(char *str);
int			init_input_struct(int ac, char **av, t_main *main);
void		print_args_errors(t_main *main, int ac);
int			create_philos(t_main *main);
void		fill_philo_struct(t_main *main, int i, int j);
int			create_forks(t_main *main);
void		philo_free(t_main *main);
int			mini_create_threads(t_main *main);
int			create_threads(t_main *main);
void		*routine(void *args);
void		routine_2(t_philo *philo, int i);
void		routine_3(t_philo *philo, int i);
void		*checker(void *args);
void		checker_2(t_main *main, int i);
void		checker_3(t_main *main, int i);
int			routine_execute(t_main *main, int i);
int			mini_destroy_threads(t_main *main);
int			destroy_threads(t_main *main);
int			join_threads(t_main *main);
int			drop_forks(t_main *main, int i);
int			philo_print(t_main *main, int id, char *stat);
int			philo_is_dead(t_main *main, int i);
void		philo_eat(t_main *main, int i);
int			philo_sleep(t_main *main, int i);
int			philo_think(t_main *main, int i);
long long	get_time(void);
long long	delta_time(long long time);
void		ft_usleep(long long time);

#endif