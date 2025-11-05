/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   philo.h                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: cgerner <cgerner@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/03/10 11:42:55 by cgerner           #+#    #+#             */
/*   Updated: 2025/05/14 17:30:53 by cgerner          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef PHILO_H
# define PHILO_H
# include <stdlib.h>
# include <stdbool.h>
# include <limits.h>
# include <stdio.h>
# include <unistd.h>
# include <pthread.h>
# include <sys/time.h>

# define NB_MAX_PHILO 300

typedef struct s_philo
{
	pthread_t		thread;
	size_t			time_to_die;
	size_t			time_to_eat;
	size_t			time_to_sleep;
	size_t			last_meal;
	int				id;
	int				times_eaten;
	pthread_mutex_t	*fork_right;
	pthread_mutex_t	*fork_left;
	pthread_mutex_t	eating;
	struct s_config	*config;
}					t_philo;

typedef struct s_config
{
	int				nb_of_philos;
	int				nb_times_to_eat;
	int				death_flag;
	int				nb_max_times_to_eat;
	size_t			start_time;
	size_t			time_to_die;
	size_t			time_to_eat;
	size_t			time_to_sleep;
	pthread_mutex_t	death_mutex;
	pthread_mutex_t	*forks;
	pthread_mutex_t	print_mutex;
	t_philo			*philo;
}					t_config;

//actions_eat.c
int			all_philos_have_eaten(t_config *config);
void		create_thread(t_config *config);
//actions.c
void		eat(t_philo *philo);
void		rest(t_philo *philo);
void		think(t_philo *philo);
//utils.c
void		print_id(char *str, t_philo *philo);
void		print_one_philo(char *str, t_philo *philo);
int			ft_strlen(char *str);
void		*error(char *tmp);
int			atoi_pos(char *str);
//time.c
size_t		time_in_ms(void);
int			ft_usleep(size_t ms, t_philo *philo);
//init.c
int			init_philo(t_config *config);
int			init(t_config *config, char **argv);
//monitor.c
void		*monitor_death(void *arg);
//parsing.c
int			parsing(int argc, char **argv);
//philo.c
int			dead_philo(t_philo *philo);

#endif