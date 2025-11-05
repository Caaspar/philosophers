/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   monitor.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: cgerner <cgerner@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/03/18 12:47:40 by cgerner           #+#    #+#             */
/*   Updated: 2025/05/14 17:08:44 by cgerner          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philo.h"

int	all_philos_have_eaten(t_config *config)
{
	int	i;

	if (config->nb_max_times_to_eat == -1)
		return (0);
	i = 0;
	while (i < config->nb_of_philos)
	{
		pthread_mutex_lock(&config->philo[i].eating);
		if (config->philo[i].times_eaten < config->nb_max_times_to_eat)
		{
			pthread_mutex_unlock(&config->philo[i].eating);
			return (0);
		}
		pthread_mutex_unlock(&config->philo[i].eating);
		i++;
	}
	return (1);
}

int	check_and_handle_death(t_config *config, t_philo *philo)
{
	pthread_mutex_lock(&philo->eating);
	pthread_mutex_lock(&config->death_mutex);
	if (config->death_flag)
	{
		pthread_mutex_unlock(&config->death_mutex);
		pthread_mutex_unlock(&philo->eating);
		return (1);
	}
	if (time_in_ms() - philo->last_meal >= config->time_to_die
		&& config->nb_of_philos != 1)
	{
		pthread_mutex_unlock(&config->death_mutex);
		print_id("died", philo);
		pthread_mutex_lock(&config->death_mutex);
		config->death_flag = 1;
		pthread_mutex_unlock(&config->death_mutex);
		pthread_mutex_unlock(&philo->eating);
		return (1);
	}
	pthread_mutex_unlock(&config->death_mutex);
	pthread_mutex_unlock(&philo->eating);
	return (0);
}

void	*monitor_death(void *arg)
{
	t_config	*config;
	int			i;

	config = (t_config *)arg;
	while (1)
	{
		i = -1;
		while (++i < config->nb_of_philos)
		{
			if (check_and_handle_death(config, &config->philo[i]))
				return (NULL);
		}
		if (config->nb_max_times_to_eat != -1)
		{
			if (all_philos_have_eaten(config))
			{
				ft_usleep(config->time_to_eat, config->philo);
				pthread_mutex_lock(&config->death_mutex);
				config->death_flag = 1;
				pthread_mutex_unlock(&config->death_mutex);
				return (NULL);
			}
		}
		ft_usleep(100, config->philo);
	}
}
