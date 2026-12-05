/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   monitor.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: rhorace <rhorace@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/02/02 13:54:15 by rhorace           #+#    #+#             */
/*   Updated: 2026/02/04 20:06:30 by rhorace          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philo.h"

static long	get_last_meal(t_philo *philo)
{
	long	v;

	pthread_mutex_lock(&philo->meal_mtx);
	v = philo->last_meal_ms;
	pthread_mutex_unlock(&philo->meal_mtx);
	return (v);
}

static int	all_full(t_rules *rules, t_philo *philo)
{
	int	i;
	int	done;

	if (rules->meals_limit < 0)
		return (0);
	i = 0;
	while (i < rules->n)
	{
		pthread_mutex_lock(&philo[i].meal_mtx);
		done = philo[i].meals_done;
		pthread_mutex_unlock(&philo[i].meal_mtx);
		if (done < rules->meals_limit)
			return (0);
		i++;
	}
	return (1);
}

void	*monitor_routine(void *arg)
{
	t_philo	*philo;
	t_rules	*rules;
	int		i;

	philo = (t_philo *)arg;
	rules = philo[0].rules;
	while (!get_stop(rules))
	{
		i = 0;
		while (i < rules->n && !get_stop(rules))
		{
			if (now_ms() - get_last_meal(&philo[i]) > rules->die)
			{
				print_state(rules, philo[i].id, "died", RED);
				set_stop(rules, 1);
				break ;
			}
			i++;
		}
		if (!get_stop(rules) && all_full(rules, philo))
			set_stop(rules, 1);
		usleep(1000);
	}
	return (NULL);
}
