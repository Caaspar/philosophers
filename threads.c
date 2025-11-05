/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   threads.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: cgerner <cgerner@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/13 18:16:44 by caspar            #+#    #+#             */
/*   Updated: 2025/05/15 10:54:31 by cgerner          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philo.h"

void	handle_one_philo(t_philo *philo)
{
	pthread_mutex_lock(&philo->config->death_mutex);
	if (!philo->config->death_flag)
	{
		philo->config->death_flag = 1;
		print_one_philo("died", philo);
	}
	pthread_mutex_unlock(&philo->config->death_mutex);
}

void	*routine(void *arg)
{
	t_philo		*philo;

	philo = (t_philo *)arg;
	if (philo->config->nb_of_philos == 1)
	{
		handle_one_philo(philo);
		return (NULL);
	}
	if (philo->id % 2 == 0)
		ft_usleep(philo->config->time_to_eat / 2, philo);
	if (philo->config->nb_of_philos != 1)
	{
		while (1)
		{
			eat(philo);
			if (dead_philo(philo))
				return (NULL);
			rest(philo);
			if (dead_philo(philo))
				return (NULL);
			think(philo);
		}
	}
	return (NULL);
}

int	start_philo(t_config *config, int i)
{
	pthread_mutex_lock(&config->philo[i].eating);
	config->philo[i].last_meal = config->start_time;
	if (pthread_create(&config->philo[i].thread,
			NULL, &routine, (void *)&config->philo[i]) != 0)
	{
		pthread_mutex_unlock(&config->philo[i].eating);
		error("\033[31mError in pthread_create\033[0m\n");
		return (1);
	}
	pthread_mutex_unlock(&config->philo[i].eating);
	return (0);
}

void	create_thread(t_config *config)
{
	pthread_t	monitor;
	int			i;
	int			j;

	i = 0;
	while (i < config->nb_of_philos)
	{
		if (start_philo(config, i))
			return ;
		i++;
	}
	if (pthread_create(&monitor, NULL, &monitor_death, (void *) config) != 0)
	{
		error("\033[31mError in pthread_create\033[0m\n");
		return ;
	}
	if (pthread_join(monitor, NULL) != 0)
		error("\033[31mError in pthread_join\033[0m\n");
	j = -1;
	while (++j < i)
	{
		if (pthread_join(config->philo[j].thread, NULL) != 0)
			return (error("\033[31mError in pthread_join\033[0m\n"), (void) NULL);
	}
}
