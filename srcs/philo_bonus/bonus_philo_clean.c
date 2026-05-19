/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   bonus_philo_clean.c                                :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: etessoer <etessoer@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/03/01 12:17:14 by etessoer          #+#    #+#             */
/*   Updated: 2026/03/02 15:28:08 by etessoer         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "bonus_philosopher.h"

void	ft_free_all(t_data *data)
{
	int	i;

	i = 0;
	while (i < data->nb_philo)
		free(data->philo[i++].death_thread);
	free(data->process);
	free(data->philo);
	free(data->yum);
	sem_close(data->stop);
	sem_close(data->print);
	sem_close(data->meal);
	sem_close(data->eaten);
	sem_close(data->someone_died);
	sem_close(data->forks);
	sem_close(data->finished);
	ft_kill_sem();
	free(data);
}

void	ft_free_all_exit(t_data *data)
{
	int	i;

	i = 0;
	while (i < data->nb_philo && data->philo[i].death_thread != NULL)
		free(data->philo[i++].death_thread);
	if (data->process)
		free(data->process);
	if (data->philo)
		free(data->philo);
	if (data->yum)
		free(data->yum);
	sem_close(data->stop);
	sem_close(data->print);
	sem_close(data->meal);
	sem_close(data->eaten);
	sem_close(data->someone_died);
	sem_close(data->forks);
	sem_close(data->finished);
	ft_kill_sem();
	free(data);
	exit(1);
}

void	ft_kill_sem(void)
{
	sem_unlink("/stop");
	sem_unlink("/print");
	sem_unlink("/meal");
	sem_unlink("/eaten");
	sem_unlink("/someone_died");
	sem_unlink("/forks");
	sem_unlink("/finished");
}
