/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   philo_clean.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: etessoer <etessoer@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/03/01 12:17:14 by etessoer          #+#    #+#             */
/*   Updated: 2026/03/02 11:09:22 by etessoer         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philosopher.h"

void	ft_free_all(t_data *data)
{
	int	i;

	i = 0;
	free(data->death_thread);
	free(data->forks);
	free(data->philo);
	free(data->thread);
	free(data);
}

void	ft_join_all(t_data *data)
{
	int	i;

	i = 0;
	while (i < data->nb_philo)
	{
		pthread_join(data->thread[i], NULL);
		i++;
	}
	pthread_join(*data->death_thread, NULL);
}

void	ft_kill_mutex(t_data *data)
{
	int	i;

	i = 0;
	while (i < data->nb_philo)
	{
		pthread_mutex_destroy(&data->forks[i]);
		i++;
	}
	pthread_mutex_destroy(&data->stop);
	pthread_mutex_destroy(&data->print);
	pthread_mutex_destroy(&data->meal);
	pthread_mutex_destroy(&data->eaten);
	pthread_mutex_destroy(&data->wait);
}
