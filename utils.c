/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   utils.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: cgerner <cgerner@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/03/13 11:16:17 by cgerner           #+#    #+#             */
/*   Updated: 2025/05/15 10:45:27 by cgerner          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philo.h"

void	print_id(char *str, t_philo *philo)
{
	if (philo->config->nb_of_philos != 1)
	{
		pthread_mutex_lock(&philo->config->death_mutex);
		if (philo->config->death_flag)
		{
			pthread_mutex_unlock(&philo->config->death_mutex);
			return ;
		}
		pthread_mutex_unlock(&philo->config->death_mutex);
	}
	pthread_mutex_lock(&philo->config->print_mutex);
	pthread_mutex_lock(&philo->config->death_mutex);
	if (!philo->config->death_flag)
	{
		printf("%zu %d %s\n", time_in_ms()
			- philo->config->start_time, philo->id, str);
	}
	pthread_mutex_unlock(&philo->config->death_mutex);
	pthread_mutex_unlock(&philo->config->print_mutex);
}

void	print_one_philo(char *str, t_philo *philo)
{
	pthread_mutex_lock(&philo->config->print_mutex);
	printf("%zu %d %s\n", time_in_ms()
		- philo->config->start_time, philo->id, str);
	pthread_mutex_unlock(&philo->config->print_mutex);
}

int	ft_strlen(char *str)
{
	int	length;

	length = 0;
	while (str[length])
		length++;
	return (length);
}

void	*error(char *tmp)
{
	write(2, "\033[31mError\033[0m\n", 16);
	write(2, tmp, ft_strlen(tmp));
	return (0);
}

int	atoi_pos(char *str)
{
	int					i;
	unsigned long long	result;

	i = 0;
	result = 0;
	if (!str || str[0] == '\0')
		return (-1);
	while (str[i] >= '0' && str[i] <= '9')
	{
		result = result * 10 + (str[i] - '0');
		i++;
	}
	return (result);
}
