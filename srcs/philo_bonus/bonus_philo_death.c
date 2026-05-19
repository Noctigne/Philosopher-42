/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   bonus_philo_death.c                                :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: etessoer <etessoer@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/03/01 12:26:11 by etessoer          #+#    #+#             */
/*   Updated: 2026/03/02 14:48:54 by etessoer         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "bonus_philosopher.h"

void	*ft_check_death(void *arg)
{
	t_philo			*philo;

	philo = (t_philo *)arg;
	while (1)
	{
		if (ft_is_dead(philo))
			return (NULL);
		ft_as_miam_miam_assez(philo);
		usleep(10000);
	}
	return (NULL);
}

int	ft_is_dead(t_philo *philo)
{
	sem_wait(philo->data->meal);
	if (ft_get_time_ms() - philo->last_meal
		> philo->data->time_to_die)
	{
		sem_post(philo->data->meal);
		sem_wait(philo->data->print);
		sem_wait(philo->data->stop);
		printf("%ld %d %s\n", ft_get_time_ms() - philo->data->start_time,
			philo->id, "died");
		philo->finished = 1;
		sem_post(philo->data->someone_died);
		sem_post(philo->data->stop);
		return (1);
	}
	sem_post(philo->data->meal);
	return (0);
}

void	ft_as_miam_miam_assez(t_philo *philo)
{
	sem_wait(philo->data->eaten);
	if (philo->meals_eaten == philo->data->must_eat && philo->finished == 0)
	{
		philo->finished = 1;
		sem_post(philo->data->finished);
	}
	sem_post(philo->data->eaten);
}
