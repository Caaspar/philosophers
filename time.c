/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   time.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: cgerner <cgerner@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/03/14 10:49:27 by cgerner           #+#    #+#             */
/*   Updated: 2025/05/14 17:07:31 by cgerner          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philo.h"

//Contient le temps actuel en millisecondes
size_t	time_in_ms(void)
{
	struct timeval	tv;

	gettimeofday(&tv, NULL);
	return ((tv.tv_sec * 1000) + (tv.tv_usec / 1000));
}

//Permet de faire une pause pendant un certain nombre de millisecondes
int	ft_usleep(size_t ms, t_philo *philo)
{
	size_t	start_time;

	start_time = time_in_ms();
	while (time_in_ms() - start_time < ms)
	{
		pthread_mutex_lock(&philo->config->death_mutex);
		if (philo->config->death_flag)
		{
			pthread_mutex_unlock(&philo->config->death_mutex);
			break ;
		}
		pthread_mutex_unlock(&philo->config->death_mutex);
		usleep(500);
	}
	return (0);
}
