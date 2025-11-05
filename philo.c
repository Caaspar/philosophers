/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   philo.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: cgerner <cgerner@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/03/10 11:42:48 by cgerner           #+#    #+#             */
/*   Updated: 2025/05/15 10:54:19 by cgerner          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philo.h"

void	destroy(t_config *config)
{
	int	i;

	i = 0;
	if (config->forks != NULL)
	{
		while (i < config->nb_of_philos)
		{
			pthread_mutex_destroy(&config->forks[i]);
			i++;
		}
	}
	i = 0;
	if (config->philo != NULL)
	{
		while (i < config->nb_of_philos)
		{
			pthread_mutex_destroy(&config->philo[i].eating);
			i++;
		}
	}
	pthread_mutex_destroy(&config->death_mutex);
	free(config->forks);
	config->forks = NULL;
	free(config->philo);
	config->philo = NULL;
}

//Check si un philosophe est mort
int	dead_philo(t_philo *philo)
{
	size_t	last_meal;

	pthread_mutex_lock(&philo->config->death_mutex);
	if (philo->config->death_flag)
	{
		pthread_mutex_unlock(&philo->config->death_mutex);
		return (1);
	}
	pthread_mutex_unlock(&philo->config->death_mutex);
	pthread_mutex_lock(&philo->eating);
	last_meal = philo->last_meal;
	if (time_in_ms() - last_meal >= philo->config->time_to_die)
	{
		pthread_mutex_unlock(&philo->eating);
		return (1);
	}
	pthread_mutex_unlock(&philo->eating);
	return (0);
}

int	main(int argc, char **argv)
{
	t_config	config;

	config = (t_config){0};
	if (argc == 5 || argc == 6)
	{
		if (!parsing(argc, argv))
			return (1);
		init(&config, argv);
		if (!init_philo(&config))
		{
			destroy(&config);
			return (1);
		}
		create_thread(&config);
		destroy(&config);
	}
	else
		return (error("\033[31mThe number of arguments is incorrect\033[0m\n"), 1);
	return (0);
}
