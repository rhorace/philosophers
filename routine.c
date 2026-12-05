/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   routine.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: rhorace <rhorace@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/02/02 13:54:27 by rhorace           #+#    #+#             */
/*   Updated: 2026/02/16 14:04:42 by rhorace          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philo.h"

static void	lock_two_forks(t_philo *philo)
{
	pthread_mutex_t	*first;
	pthread_mutex_t	*second;

	if (philo->id % 2 == 0)
	{
		first = philo->right_fork_mtx;
		second = philo->left_fork_mtx;
	}
	else
	{
		first = philo->left_fork_mtx;
		second = philo->right_fork_mtx;
	}
	pthread_mutex_lock(first);
	print_state(philo->rules, philo->id, "has taken a fork", CYAN);
	pthread_mutex_lock(second);
	print_state(philo->rules, philo->id, "has taken a fork", CYAN);
}

static void	unlock_two_forks(t_philo *philo)
{
	pthread_mutex_unlock(philo->left_fork_mtx);
	pthread_mutex_unlock(philo->right_fork_mtx);
}

static void	do_eat(t_philo *philo)
{
	lock_two_forks(philo);
	pthread_mutex_lock(&philo->meal_mtx);
	philo->meals_done++;
	pthread_mutex_unlock(&philo->meal_mtx);
	print_eat(philo->rules, philo->id, philo->meals_done);
	ms_sleep(philo->rules->eat, philo->rules);
	pthread_mutex_lock(&philo->meal_mtx);
	philo->last_meal_ms = now_ms();
	pthread_mutex_unlock(&philo->meal_mtx);
	unlock_two_forks(philo);
}

static void	one_philo_case(t_philo *philo)
{
	pthread_mutex_lock(philo->left_fork_mtx);
	print_state(philo->rules, philo->id, "has taken a fork", CYAN);
	ms_sleep(philo->rules->die + 1, philo->rules);
	pthread_mutex_unlock(philo->left_fork_mtx);
}

void	*philo_routine(void *arg)
{
	t_philo	*philo;

	philo = (t_philo *)arg;
	if (philo->rules->n == 1)
		return (one_philo_case(philo), NULL);
	if (philo->id % 2 == 0)
		usleep(1000);
	while (!get_stop(philo->rules))
	{
		do_eat(philo);
		print_state(philo->rules, philo->id, "is sleeping", BLUE);
		ms_sleep(philo->rules->sleep, philo->rules);
		print_state(philo->rules, philo->id, "is thinking", YELLOW);
		if (philo->rules->n % 2 == 1)
		{
			if ((philo->rules->eat * 2 - philo->rules->sleep) > 0)
				usleep((philo->rules->eat * 2 - philo->rules->sleep) * 1000);
		}
	}
	return (NULL);
}
