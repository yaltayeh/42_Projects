/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   routine.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: yaltayeh <yaltayeh@student.42amman.com>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/04 10:18:23 by yaltayeh          #+#    #+#             */
/*   Updated: 2025/06/16 08:07:30 by yaltayeh         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philo.h"

void	*philo_routine(void *arg)
{
	t_philo	*philo;

	philo = (t_philo *)arg;
	if (ready_steady_go(philo->table) == -1)
		return (NULL);
	if (philo->id & 1)
		usleep(500);
	while (1)
	{
		if (philo->id & 1)
			usleep(259);
		if (check_dead(philo->table))
			break ;
		print(philo, "is thinking", 0);
		if (eating(philo))
			break ;
		if (check_dead(philo->table))
			break ;
		print(philo, "is sleeping", 0);
		best_usleep(philo->table, philo->table->t2sleep);
	}
	return (arg);
}
