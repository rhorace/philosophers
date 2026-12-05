/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   philo.h                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: rhorace <rhorace@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/02/02 13:55:15 by rhorace           #+#    #+#             */
/*   Updated: 2026/02/16 12:28:12 by rhorace          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef PHILO_H
# define PHILO_H

# include <pthread.h>
# include <sys/time.h>
# include <unistd.h>
# include <stdlib.h>
# include <stdio.h>

# define NC "\e[0m"
# define BLUE "\e[34m"
# define MAGENTA "\e[35m"
# define CYAN "\e[36m"
# define GREEN "\e[32m"
# define YELLOW "\e[33m"
# define RED "\e[31m"

typedef struct s_rules
{
	int				n;
	long			die;
	long			eat;
	long			sleep;
	int				meals_limit;
	long			start_ms;
	int				stop;

	pthread_mutex_t	stop_mtx;
	pthread_mutex_t	print_mtx;
	pthread_mutex_t	*forks_mtx;

	struct s_philo	*philos;
}	t_rules;

typedef struct s_philo
{
	int				id;
	pthread_t		th;
	pthread_mutex_t	meal_mtx;
	long			last_meal_ms;
	int				meals_done;
	pthread_mutex_t	*left_fork_mtx;
	pthread_mutex_t	*right_fork_mtx;
	t_rules			*rules;
}	t_philo;

/* init */
int		init_all(t_rules *rules, int ac, char **av);
void	destroy_all(t_rules *rules);

/* threads */
void	*philo_routine(void *arg);
void	*monitor_routine(void *arg);

/* time */
long	now_ms(void);
void	ms_sleep(long ms, t_rules *rules);

/* state */
int		get_stop(t_rules *rules);
void	set_stop(t_rules *rules, int v);
void	print_state(t_rules *rules, int id, const char *msg, char *color);
void	print_eat(t_rules *rules, int id, int meal_done);

/* parse */
int		ft_atoi_pos(const char *s);

#endif
