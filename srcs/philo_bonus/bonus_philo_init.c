/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   bonus_philo_init.c                                 :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: etessoer <etessoer@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/03/01 12:15:54 by etessoer          #+#    #+#             */
/*   Updated: 2026/03/02 15:33:26 by etessoer         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "bonus_philosopher.h"

t_data	*ft_init(int argc, char **argv)
{
	t_data			*data;

	data = malloc(sizeof(t_data));
	if (!data)
		return (exit(1), NULL);
	data->nb_philo = ft_atoi(argv[1]);
	data->time_to_die = ft_atoi(argv[2]);
	data->time_to_eat = ft_atoi(argv[3]);
	data->time_to_sleep = ft_atoi(argv[4]);
	data->process = malloc(sizeof(int) * data->nb_philo);
	if (!data->process)
		return (ft_free_all_exit(data), NULL);
	data->yum = malloc(sizeof(pthread_t));
	if (!data->yum)
		return (ft_free_all_exit(data), NULL);
	data->start_time = ft_get_time_ms();
	data->finished = 0;
	if (argc == 6)
		data->must_eat = ft_atoi(argv[5]);
	else
		data->must_eat = -1;
	data->philo = malloc(sizeof(t_philo) * data->nb_philo);
	if (!data->philo)
		return (ft_free_all_exit(data), NULL);
	return (ft_create_sem(data), data);
}

void	ft_create_sem(t_data *data)
{
	data->stop = sem_open("/stop", O_CREAT, 0644, 1);
	if (data->stop == SEM_FAILED)
		return (ft_free_all_exit(data));
	data->print = sem_open("/print", O_CREAT, 0644, 1);
	if (data->print == SEM_FAILED)
		return (ft_free_all_exit(data));
	data->meal = sem_open("/meal", O_CREAT, 0644, 1);
	if (data->meal == SEM_FAILED)
		return (ft_free_all_exit(data));
	data->eaten = sem_open("/eaten", O_CREAT, 0644, 1);
	if (data->eaten == SEM_FAILED)
		return (ft_free_all_exit(data));
	data->someone_died = sem_open("/someone_died", O_CREAT, 0644, 0);
	if (data->someone_died == SEM_FAILED)
		return (ft_free_all_exit(data));
	data->forks = sem_open("/forks", O_CREAT, 0644, data->nb_philo);
	if (data->forks == SEM_FAILED)
		return (ft_free_all_exit(data));
	data->finished = sem_open("/finished", O_CREAT, 0644, 0);
	if (data->finished == SEM_FAILED)
		return (ft_free_all_exit(data));
}

void	ft_create_philo(t_data *data)
{
	int	i;

	i = 0;
	while (i < data->nb_philo)
	{
		ft_launch_philo(data, i);
		i++;
	}
}

void	ft_launch_philo(t_data *data, int id)
{
	pid_t	pid;

	data->philo[id].data = data;
	data->philo[id].id = id + 1;
	data->philo[id].last_time = ft_get_time_ms();
	data->philo[id].last_meal = ft_get_time_ms();
	data->philo[id].meals_eaten = 0;
	data->philo[id].finished = 0;
	data->philo[id].death_thread = malloc(sizeof(pthread_t));
	if (!data->philo[id].death_thread)
		return (ft_free_all_exit(data));
	pid = fork();
	if (pid == -1)
		ft_free_all_exit(data);
	if (pid == 0)
		routine(&data->philo[id]);
	else
		data->process[id] = pid;
}
