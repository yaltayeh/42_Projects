/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   utils.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: yaltayeh <yaltayeh@student.42amman.com>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/03/14 23:54:00 by yaltayeh          #+#    #+#             */
/*   Updated: 2025/06/16 18:58:27 by yaltayeh         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philo.h"

long	ft_atol(char *s)
{
	long	n;

	n = 0;
	while (*s >= '0' && *s <= '9')
		n = n * 10 + *s++ - '0';
	return (n);	
}

long	get_time_now(void)
{
	struct timeval	now;

	gettimeofday(&now, NULL);
	return (now.tv_sec * 1000 + now.tv_usec / 1000);
}

int	best_usleep(t_philo *philo, long millisecond)
{
	long	start;

	start = get_time_now();
	while (get_time_now() - start < millisecond)
	{
		if (check_dead(philo))
			return (1);
		usleep(50);
	}
	return (0);
}

void	print(t_philo *philo, char *msg, int force)
{
	if (!force && check_dead(philo))
		return ;
	sem_wait(philo->table->print_sem);
	printf("%lu %d %s\n", \
		get_time_now() - philo->table->start_time, \
		philo->id, msg);
	sem_post(philo->table->print_sem);
}
