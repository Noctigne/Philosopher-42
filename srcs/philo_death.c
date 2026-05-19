/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   philo_death.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: etessoer <etessoer@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/03/01 12:26:11 by etessoer          #+#    #+#             */
/*   Updated: 2026/03/02 11:07:39 by etessoer         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philosopher.h"

void	*ft_check_death(void *arg)
{
	t_data	*data;
	int		i;

	data = (t_data *)arg;
	while (1)
	{
		i = 0;
		while (i < data->nb_philo)
		{
			if (ft_is_dead(&data->philo[i]))
				return (NULL);
			ft_as_miam_miam_assez(&data->philo[i]);
			pthread_mutex_lock(&data->eaten);
			if (data->finished >= data->nb_philo)
				return (pthread_mutex_unlock(&data->eaten), NULL);
			pthread_mutex_unlock(&data->eaten);
			i++;
		}
		usleep(10000);
	}
	return (NULL);
}

int	ft_is_dead(t_philo *philo)
{
	pthread_mutex_lock(&philo->data->meal);
	if (ft_get_time_ms() - philo->last_meal
		> philo->data->time_to_die)
	{
		pthread_mutex_unlock(&philo->data->meal);
		pthread_mutex_lock(&philo->data->print);
		pthread_mutex_lock(&philo->data->stop);
		if (philo->data->someone_died == 0)
			printf("%ld %d %s\n",
				ft_get_time_ms() - philo->data->start_time, philo->id, "died");
		philo->data->someone_died = 1;
		pthread_mutex_unlock(&philo->data->print);
		pthread_mutex_unlock(&philo->data->stop);
		return (1);
	}
	pthread_mutex_unlock(&philo->data->meal);
	pthread_mutex_lock(&philo->data->stop);
	if (philo->data->someone_died == 1)
		return (pthread_mutex_unlock(&philo->data->stop), 1);
	pthread_mutex_unlock(&philo->data->stop);
	return (0);
}

void	ft_as_miam_miam_assez(t_philo *philo)
{
	pthread_mutex_lock(&philo->data->eaten);
	if (philo->meals_eaten == philo->data->must_eat && philo->finished == 0)
	{
		philo->finished = 1;
		philo->data->finished += 1;
	}
	pthread_mutex_unlock(&philo->data->eaten);
}
