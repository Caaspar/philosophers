/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   init.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: cgerner <cgerner@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/03/14 11:43:39 by cgerner           #+#    #+#             */
/*   Updated: 2025/05/15 10:47:12 by cgerner          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philo.h"

int	init_arg(t_config *config, char **argv)
{
	config->nb_of_philos = atoi_pos(argv[1]);
	config->time_to_die = atoi_pos(argv[2]);
	config->time_to_eat = atoi_pos(argv[3]);
	config->time_to_sleep = atoi_pos(argv[4]);
	if (!config->nb_of_philos || !config->time_to_die
		|| !config->time_to_eat || !config->time_to_sleep)
		return (0);
	if (argv[5])
		config->nb_max_times_to_eat = atoi_pos(argv[5]);
	else
		config->nb_max_times_to_eat = -1;
	config->death_flag = 0;
	config->forks = NULL;
	config->philo = NULL;
	return (1);
}

//si i = 4 et qu'il y a 5 philosophes, alors (4 + 1) % 5 = 0,
//ce qui signifie que le philosophe 4 (dernier) partage sa
//fourchette de droite avec le philosophe 0 (premier).
//Initialise les proprietes de chaque philosophes
int	init_philo(t_config *config)
{
	int	i;

	i = 0;
	config->start_time = time_in_ms();
	while (i < config->nb_of_philos)
	{
		config->philo[i].id = i + 1;
		config->philo[i].times_eaten = 0;
		config->philo[i].time_to_die = config->time_to_die;
		config->philo[i].time_to_eat = config->time_to_eat;
		config->philo[i].time_to_sleep = config->time_to_sleep;
		config->philo[i].config = config;
		config->philo[i].fork_left = &config->forks[i];
		config->philo[i].fork_right = &config->forks[(i + 1)
			% config->nb_of_philos];
		if (pthread_mutex_init(&config->philo[i].eating, NULL) != 0)
		{
			error("\033[31mError initializing mutex\033[0m\n");
			return (0);
		}
		i++;
	}
	return (1);
}

//Initialise en fonction des arguments ainsi que les mutex.
//1 fourchette par philo
int	init(t_config *config, char **argv)
{
	int	i;

	i = 0;
	if (!init_arg(config, argv))
		return (0);
	config->forks = malloc(sizeof(pthread_mutex_t) * config->nb_of_philos);
	if (!config->forks)
		return (0);
	config->philo = malloc(sizeof(t_philo) * config->nb_of_philos);
	if (!config->philo)
		return (0);
	while (i < config->nb_of_philos)
	{
		pthread_mutex_init(&config->forks[i], NULL);
		i++;
	}
	if (pthread_mutex_init(&config->print_mutex, NULL) != 0)
		return (error("\033[31mError initializing mutex\033[0m\n"), 0);
	if (pthread_mutex_init(&config->death_mutex, NULL) != 0)
		return (error("\033[31mError initializing mutex\033[0m\n"), 0);
	return (1);
}
