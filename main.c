/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: rhorace <rhorace@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/02/02 13:54:02 by rhorace           #+#    #+#             */
/*   Updated: 2026/02/03 17:32:37 by rhorace          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philo.h"

int	main(int ac, char **av)
{
	t_rules		rules;
	pthread_t	mon;
	int			i;

	if (init_all(&rules, ac, av) != 0)
		return (1);
	i = 0;
	while (i < rules.n)
	{
		if (pthread_create(&rules.philos[i].th, NULL, \
philo_routine, &rules.philos[i]) != 0)
			return (set_stop(&rules, 1), destroy_all(&rules), 1);
		i++;
	}
	if (pthread_create(&mon, NULL, monitor_routine, rules.philos) != 0)
		return (set_stop(&rules, 1), destroy_all(&rules), 1);
	i = 0;
	while (i < rules.n)
		pthread_join(rules.philos[i++].th, NULL);
	pthread_join(mon, NULL);
	destroy_all(&rules);
	return (0);
}
