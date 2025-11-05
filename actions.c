/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   actions.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: cgerner <cgerner@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/03/13 15:00:59 by cgerner           #+#    #+#             */
/*   Updated: 2025/05/14 17:25:32 by cgerner          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philo.h"

//Simule le sommeil d'un philosophe.
void	rest(t_philo *philo)
{
	pthread_mutex_lock(&philo->config->death_mutex);
	if (philo->config->death_flag)
	{
		pthread_mutex_unlock(&philo->config->death_mutex);
		return ;
	}
	pthread_mutex_unlock(&philo->config->death_mutex);
	if (philo->config->nb_max_times_to_eat != -1
		&& all_philos_have_eaten(philo->config))
	{
		ft_usleep(philo->config->time_to_eat, philo);
		pthread_mutex_lock(&philo->config->death_mutex);
		philo->config->death_flag = 1;
		pthread_mutex_unlock(&philo->config->death_mutex);
		return ;
	}
	print_id("is sleeping", philo);
	ft_usleep(philo->config->time_to_sleep, philo);
}

//Simule la reflexion d'un philosophe
void	think(t_philo *philo)
{
	pthread_mutex_lock(&philo->config->death_mutex);
	if (philo->config->death_flag)
	{
		pthread_mutex_unlock(&philo->config->death_mutex);
		return ;
	}
	pthread_mutex_unlock(&philo->config->death_mutex);
	if (philo->config->nb_max_times_to_eat != -1
		&& all_philos_have_eaten(philo->config))
	{
		ft_usleep(philo->config->time_to_eat, philo);
		pthread_mutex_lock(&philo->config->death_mutex);
		philo->config->death_flag = 1;
		pthread_mutex_unlock(&philo->config->death_mutex);
		return ;
	}
	print_id("is thinking", philo);
}
