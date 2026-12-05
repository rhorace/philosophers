/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   init.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: rhorace <rhorace@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/02/02 13:53:47 by rhorace           #+#    #+#             */
/*   Updated: 2026/02/06 10:33:40 by rhorace          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philo.h"

static int	init_mutexes(t_rules *rules)
{
	if (pthread_mutex_init(&rules->stop_mtx, NULL) != 0)
		return (1);
	if (pthread_mutex_init(&rules->print_mtx, NULL) != 0)
		return (1);
	return (0);
}

static int	init_forks(t_rules *rules)
{
	int	i;

	rules->forks_mtx = (pthread_mutex_t *)malloc(sizeof(pthread_mutex_t) * \
rules->n);
	if (!rules->forks_mtx)
		return (1);
	i = 0;
	while (i < rules->n)
	{
		if (pthread_mutex_init(&rules->forks_mtx[i], NULL) != 0)
			return (1);
		i++;
	}
	return (0);
}

static int	init_philos(t_rules *rules)
{
	int	i;

	rules->philos = (t_philo *)malloc(sizeof(t_philo) * rules->n);
	if (!rules->philos)
		return (1);
	i = 0;
	while (i < rules->n)
	{
		rules->philos[i].id = i + 1;
		rules->philos[i].rules = rules;
		rules->philos[i].meals_done = 0;
		rules->philos[i].last_meal_ms = rules->start_ms;
		if (pthread_mutex_init(&rules->philos[i].meal_mtx, NULL) != 0)
			return (1);
		rules->philos[i].left_fork_mtx = &rules->forks_mtx[i];
		rules->philos[i].right_fork_mtx = &rules->forks_mtx[(i + 1) % rules->n];
		i++;
	}
	return (0);
}

int	init_all(t_rules *rules, int ac, char **av)
{
	if (ac != 5 && ac != 6)
		return (printf("Usage: %s n die eat sleep [meals]\n", av[0]), 1);
	rules->n = ft_atoi_pos(av[1]);
	rules->die = ft_atoi_pos(av[2]);
	rules->eat = ft_atoi_pos(av[3]);
	rules->sleep = ft_atoi_pos(av[4]);
	rules->meals_limit = -1;
	if (ac == 6)
		rules->meals_limit = ft_atoi_pos(av[5]);
	if (rules->n <= 0 || rules->die <= 0 || rules->eat <= 0 || \
rules->sleep <= 0 || rules->meals_limit == 0)
		return (printf("%sError: invalid arguments%s\n", RED, NC), 1);
	rules->stop = 0;
	rules->forks_mtx = NULL;
	rules->philos = NULL;
	if (init_mutexes(rules) != 0)
		return (printf("Error: mutex init\n"), 1);
	rules->start_ms = now_ms();
	if (init_forks(rules) != 0 || init_philos(rules) != 0)
		return (printf("Error: init\n"), destroy_all(rules), 1);
	return (0);
}

void	destroy_all(t_rules *rules)
{
	int	i;

	if (rules->forks_mtx)
	{
		i = 0;
		while (i < rules->n)
			pthread_mutex_destroy(&rules->forks_mtx[i++]);
		free(rules->forks_mtx);
	}
	if (rules->philos)
	{
		i = 0;
		while (i < rules->n)
			pthread_mutex_destroy(&rules->philos[i++].meal_mtx);
		free(rules->philos);
	}
	pthread_mutex_destroy(&rules->stop_mtx);
	pthread_mutex_destroy(&rules->print_mtx);
}
