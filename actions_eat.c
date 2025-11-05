/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   actions_eat.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: cgerner <cgerner@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/13 18:00:58 by caspar            #+#    #+#             */
/*   Updated: 2025/05/14 17:25:25 by cgerner          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philo.h"

int	check_death_and_release(t_philo *philo,
		pthread_mutex_t *first, pthread_mutex_t *second)
{
	pthread_mutex_lock(&philo->config->death_mutex);
	if (philo->config->death_flag)
	{
		pthread_mutex_unlock(&philo->config->death_mutex);
		if (second)
			pthread_mutex_unlock(second);
		if (first)
			pthread_mutex_unlock(first);
		return (1);
	}
	pthread_mutex_unlock(&philo->config->death_mutex);
	return (0);
}

int	take_forks(t_philo *philo)
{
	pthread_mutex_t	*first;
	pthread_mutex_t	*second;

	if (philo->id % 2 == 0)
	{
		first = philo->fork_left;
		second = philo->fork_right;
	}
	else
	{
		first = philo->fork_right;
		second = philo->fork_left;
	}
	pthread_mutex_lock(first);
	if (check_death_and_release(philo, first, NULL))
		return (0);
	print_id("has taken a fork", philo);
	pthread_mutex_lock(second);
	if (check_death_and_release(philo, first, second))
		return (0);
	print_id("has taken a fork", philo);
	return (1);
}

void	start_eating(t_philo *philo)
{
	pthread_mutex_lock(&philo->eating);
	philo->last_meal = time_in_ms();
	philo->times_eaten++;
	pthread_mutex_unlock(&philo->eating);
	print_id("is eating", philo);
	ft_usleep(philo->config->time_to_eat, philo);
	pthread_mutex_unlock(philo->fork_left);
	pthread_mutex_unlock(philo->fork_right);
}

void	eat(t_philo *philo)
{
	long long		delay;

	if (philo->id % 2 != 0)
	{
		delay = philo->config->time_to_die
			- (philo->config->time_to_eat + philo->config->time_to_sleep);
		if (delay > 0)
			ft_usleep(delay / 3, philo);
	}
	if (philo->config->nb_max_times_to_eat != -1
		&& all_philos_have_eaten(philo->config))
	{
		ft_usleep(philo->config->time_to_eat, philo);
		pthread_mutex_lock(&philo->config->death_mutex);
		philo->config->death_flag = 1;
		pthread_mutex_unlock(&philo->config->death_mutex);
		return ;
	}
	if (!take_forks(philo))
		return ;
	if (check_death_and_release(philo, philo->fork_left, philo->fork_right))
		return ;
	start_eating(philo);
}
