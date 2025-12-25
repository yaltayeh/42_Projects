/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   philo.h                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: yaltayeh <yaltayeh@student.42amman.com>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/02/20 11:25:04 by yaltayeh          #+#    #+#             */
/*   Updated: 2025/06/16 17:43:24 by yaltayeh         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef PHILO_H
# define PHILO_H

# include <pthread.h>
# include <stdlib.h>
# include <string.h>
# include <stdio.h>
# include <sys/time.h>
# include <unistd.h>

# define DEFAULT_MUTEX PTHREAD_MUTEX_INITIALIZER

typedef struct s_sister
{
	long			last_meal;
	pthread_mutex_t	time_lock;
	long			t2die;

	int				meals_eaten;
	pthread_mutex_t	count_lock;
	int				nb_meals;

	struct s_philo	*victim;
}	t_sister;

typedef struct s_philo
{
	int				id;
	pthread_t		tid;
	int				is_created;
	pthread_mutex_t	*lfork;
	pthread_mutex_t	*rfork;
	struct s_table	*table;
	t_sister		sister;
}	t_philo;

typedef struct s_table
{
	int				nb_philo;
	t_philo			*philos;

	long			t2die;
	long			t2eat;
	long			t2sleep;
	int				nb_meals;

	long			start_time;

	pthread_mutex_t	run_lock;
	int				is_running;

	pthread_mutex_t	*forks_lock;

	int				died_id;
	pthread_mutex_t	dead_lock;

	pthread_mutex_t	print_lock;
}	t_table;

long	get_time_now(void);
void	print(t_philo *philo, char *msg, int force);
void	*philo_routine(void *arg);
int		best_usleep(t_table *table, long millisecond);

/*  dead  */
int		check_dead(t_table *table);
void	sister_watching(t_table *table);

/*  simulation  */
int		start_simulation(t_table *table);
void	end_simulation(t_table *table);
void	free_table(t_table *table);
int		ready_steady_go(t_table *table);

/*  eating  */
int		eating(t_philo *philo);
void	meals_eaten(t_sister *sister);

/*  init  */
int		check_args(int argc, char **argv);
int		init_table(t_table *table, int argc, char **argv);
long	ft_atol(char *s);

#endif