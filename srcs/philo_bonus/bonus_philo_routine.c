/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   bonus_philo_routine.c                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: etessoer <etessoer@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/03/01 12:29:15 by etessoer          #+#    #+#             */
/*   Updated: 2026/03/02 14:56:07 by etessoer         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "bonus_philosopher.h"

void	routine(t_philo *philo)
{
	ft_synchro(philo);
	if (philo->id % 2 == 1)
		usleep(((philo->data->time_to_eat - (philo->data->start_time
						- ft_get_time_ms())) * 1000) / 2);
	pthread_create(philo->death_thread, NULL, &ft_check_death, philo);
	while (1)
	{
		sem_wait(philo->data->eaten);
		if (!philo->finished)
			ft_yumyum(philo);
		else
			sem_post(philo->data->eaten);
		while (ft_get_time_ms() < philo->last_time)
			usleep(100);
		if (!philo->last_msg)
			ft_print_state(philo, "is thinking");
		philo->last_msg = 1;
		usleep(1000);
	}
}

void	ft_synchro(t_philo *philo)
{
	ft_print_state(philo, "is thinking");
	philo->last_msg = 1;
}
