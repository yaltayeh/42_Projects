/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   sister.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: yaltayeh <yaltayeh@student.42amman.com>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/04 16:21:39 by yaltayeh          #+#    #+#             */
/*   Updated: 2025/04/04 21:00:21 by yaltayeh         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philo.h"

int	check_dead(t_table *table)
{
	int	is_dead;

	pthread_mutex_lock(&table->dead_lock);
	is_dead = table->died_id;
	pthread_mutex_unlock(&table->dead_lock);
	return (is_dead);
}

int	check_time(t_sister *sister, long now)
{
	t_table	*table;
	long	last_meal;

	table = sister->victim->table;
	pthread_mutex_lock(&sister->time_lock);
	last_meal = sister->last_meal;
	pthread_mutex_unlock(&sister->time_lock);
	if (now - last_meal >= sister->t2die)
	{
		pthread_mutex_lock(&table->dead_lock);
		table->died_id = sister->victim->id;
		pthread_mutex_unlock(&table->dead_lock);
		print(sister->victim, "died", 1);
		return (1);
	}
	return (0);
}

int	check_meals(t_sister *sister)
{
	int	meals_eaten;

	if (sister->nb_meals == -1)
		return (0);
	pthread_mutex_lock(&sister->count_lock);
	meals_eaten = sister->meals_eaten;
	pthread_mutex_unlock(&sister->count_lock);
	if (meals_eaten >= sister->nb_meals)
		return (1);
	return (0);
}

void	sister_watching(t_table *table)
{
	int				i;
	t_sister		*sister;
	long			now;
	int				nb_full;

	while (1)
	{
		now = get_time_now() - table->start_time;
		i = 0;
		nb_full = table->nb_philo;
		while (i < table->nb_philo)
		{
			sister = &table->philos[i].sister;
			i++;
			if (check_time(sister, now))
				return ;
			if (check_meals(sister))
				continue ;
			nb_full--;
		}
		if (nb_full == table->nb_philo)
			break ;
		usleep(67);
	}
}
