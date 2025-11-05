/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parsing.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: cgerner <cgerner@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/03/11 13:37:41 by cgerner           #+#    #+#             */
/*   Updated: 2025/05/15 10:47:38 by cgerner          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philo.h"

int	only_digit(char *str)
{
	int	i;

	if (!str || str[0] == '\0')
		return (0);
	i = 0;
	while (str[i])
	{
		if (str[i] < '0' || str[i] > '9')
			return (0);
		i++;
	}
	return (1);
}

int	parsing(int argc, char **argv)
{
	int	nb_philo;

	nb_philo = atoi_pos(argv[1]);
	if (argc < 5 || argc > 6)
		return (error("\033[31mThe number of arguments is incorrect\033[0m\n"), 0);
	if (nb_philo <= 0 || nb_philo > NB_MAX_PHILO || !only_digit(argv[1]))
		return (error
			("\033[31mThere is not the right number of philosophy\033[0m\n"), 0);
	if (atoi_pos(argv[2]) <= 0 || !only_digit(argv[2]))
		return (error("\033[31mThe time_to_die is wrong\033[0m\n"), 0);
	if (atoi_pos(argv[3]) <= 0 || !only_digit(argv[3]))
		return (error("\033[31mThe time_to_eat is wrong\033[0m\n"), 0);
	if (atoi_pos(argv[4]) <= 0 || !only_digit(argv[4]))
		return (error("\033[31mThe time_to_sleep is wrong\033[0m\n"), 0);
	if (argv[5] && (atoi_pos(argv[5]) <= 0 || !only_digit(argv[5])))
		return (error("\033[31mThe number_of_times_to_eat is wrong\033[0m\n"), 0);
	return (1);
}
