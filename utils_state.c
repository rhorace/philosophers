/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   utils_state.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: rhorace <rhorace@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/02/02 13:54:43 by rhorace           #+#    #+#             */
/*   Updated: 2026/02/06 19:24:55 by rhorace          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philo.h"

int	get_stop(t_rules *rules)
{
	int	v;

	pthread_mutex_lock(&rules->stop_mtx);
	v = rules->stop;
	pthread_mutex_unlock(&rules->stop_mtx);
	return (v);
}

void	set_stop(t_rules *rules, int v)
{
	pthread_mutex_lock(&rules->stop_mtx);
	rules->stop = v;
	pthread_mutex_unlock(&rules->stop_mtx);
}

void	print_state(t_rules *rules, int id, const char *msg, char *color)
{
	long	ts;

	pthread_mutex_lock(&rules->print_mtx);
	if (!get_stop(rules) || (msg[0] == 'd' && msg[1] == 'i'))
	{
		ts = now_ms() - rules->start_ms;
		printf("%s%ld %d %s%s\n", color, ts, id, msg, NC);
	}
	pthread_mutex_unlock(&rules->print_mtx);
}

void	print_eat(t_rules *rules, int id, int meal_done)
{
	long	ts;

	pthread_mutex_lock(&rules->print_mtx);
	if (!get_stop(rules))
	{
		ts = now_ms() - rules->start_ms;
		printf("%s%ld %d is eating %d times%s\n", GREEN, ts, id, meal_done, NC);
	}
	pthread_mutex_unlock(&rules->print_mtx);
}
