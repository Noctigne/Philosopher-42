/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   philo_init.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: etessoer <etessoer@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/03/01 12:15:54 by etessoer          #+#    #+#             */
/*   Updated: 2026/03/03 11:01:18 by etessoer         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philosopher.h"

t_data	*ft_init(int argc, char **argv)
{
	t_data			*data;

	data = malloc(sizeof(t_data));
	if (!data)
		return (NULL);
	data->nb_philo = ft_atoi(argv[1]);
	data->time_to_die = ft_atoi(argv[2]);
	data->time_to_eat = ft_atoi(argv[3]);
	data->time_to_sleep = ft_atoi(argv[4]);
	data->death_thread = malloc(sizeof(pthread_t));
	if (!data->death_thread)
		return (free(data), NULL);
	data->finished = 0;
	if (argc == 6)
		data->must_eat = ft_atoi(argv[5]);
	else
		data->must_eat = -1;
	data->someone_died = 0;
	data->thread = malloc(sizeof(pthread_t) * data->nb_philo);
	if (!data->thread)
		return (free(data->death_thread), free(data), NULL);
	data->philo = malloc(sizeof(t_philo) * data->nb_philo);
	if (!data->philo)
		return (free(data->thread), free(data->death_thread), free(data), NULL);
	return (ft_create_mutex(data), data);
}

void	ft_create_mutex(t_data *data)
{
	int	i;

	i = 0;
	pthread_mutex_init(&data->stop, NULL);
	pthread_mutex_init(&data->print, NULL);
	pthread_mutex_init(&data->meal, NULL);
	pthread_mutex_init(&data->wait, NULL);
	pthread_mutex_init(&data->eaten, NULL);
	data->forks = malloc(sizeof(pthread_mutex_t) * data->nb_philo);
	if (!data->forks)
	{
		(free(data->philo), free(data->thread));
		return (free(data->death_thread), free(data));
	}
	while (i < data->nb_philo)
	{
		pthread_mutex_init(&data->forks[i], NULL);
		if (!&data->forks[i])
		{
			(free(data->philo), free(data->thread));
			return (free(data->death_thread), free(data));
		}
		i++;
	}
}

void	ft_create_philo(t_data *data)
{
	int	i;

	i = 0;
	pthread_mutex_lock(&data->wait);
	while (i < data->nb_philo)
	{
		ft_launch_philo(data, i);
		i++;
	}
	data->start_time = ft_get_time_ms();
	pthread_mutex_unlock(&data->wait);
	pthread_create(data->death_thread, NULL, &ft_check_death, data);
}

void	ft_launch_philo(t_data *data, int id)
{
	data->philo[id].data = data;
	data->philo[id].id = id + 1;
	data->philo[id].last_time = ft_get_time_ms();
	data->philo[id].last_meal = ft_get_time_ms();
	data->philo[id].meals_eaten = 0;
	data->philo[id].finished = 0;
	data->philo[id].last_msg = 0;
	if (id == 0)
		data->philo[id].l_fork = &data->forks[data->nb_philo - 1];
	else
		data->philo[id].l_fork = &data->forks[id - 1];
	if (id == data->nb_philo)
		data->philo[id].r_fork = &data->forks[0];
	else
		data->philo[id].r_fork = &data->forks[id];
	pthread_create(&data->thread[id], NULL, &routine, &data->philo[id]);
}
