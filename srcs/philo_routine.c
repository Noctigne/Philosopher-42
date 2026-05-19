/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   philo_routine.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: etessoer <etessoer@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/03/01 12:29:15 by etessoer          #+#    #+#             */
/*   Updated: 2026/03/02 13:47:48 by etessoer         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philosopher.h"

void	*routine(void *arg)
{
	t_philo			*philo;

	philo = (t_philo *)arg;
	ft_synchro(philo);
	if (philo->id % 2 == 1)
		usleep(((philo->data->time_to_eat - (philo->data->start_time
						- ft_get_time_ms())) * 1000) / 2);
	while (1)
	{
		pthread_mutex_lock(&philo->data->eaten);
		if (!philo->finished)
			ft_yumyum(philo);
		else
			pthread_mutex_unlock(&philo->data->eaten);
		if (ft_this_is_the_end(philo))
			return (NULL);
		while (ft_get_time_ms() < philo->last_time)
			usleep(100);
		if (!philo->last_msg)
			ft_print_state(philo, "is thinking");
		philo->last_msg = 1;
		usleep(1000);
	}
}

int	ft_this_is_the_end(t_philo *philo)
{
	pthread_mutex_lock(&philo->data->stop);
	pthread_mutex_lock(&philo->data->eaten);
	if (philo->data->someone_died
		|| philo->data->nb_philo == philo->data->finished)
		return (pthread_mutex_unlock(&philo->data->stop),
			pthread_mutex_unlock(&philo->data->eaten), 1);
	pthread_mutex_unlock(&philo->data->stop);
	pthread_mutex_unlock(&philo->data->eaten);
	return (0);
}

void	ft_synchro(t_philo *philo)
{
	pthread_mutex_lock(&philo->data->wait);
	pthread_mutex_unlock(&philo->data->wait);
	ft_print_state(philo, "is thinking");
	philo->last_msg = 1;
}
