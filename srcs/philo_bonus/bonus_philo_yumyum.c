/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   bonus_philo_yumyum.c                               :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: etessoer <etessoer@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/03/01 13:45:43 by etessoer          #+#    #+#             */
/*   Updated: 2026/03/02 14:18:18 by etessoer         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "bonus_philosopher.h"

void	ft_yumyum(t_philo *philo)
{
	sem_post(philo->data->eaten);
	ft_yumyum_2(philo);
	sem_wait(philo->data->eaten);
	philo->meals_eaten++;
	sem_post(philo->data->eaten);
	while (ft_get_time_ms() < philo->last_time)
		usleep(100);
	philo->last_time = ft_get_time_ms() + philo->data->time_to_sleep;
	sem_post(philo->data->forks);
	sem_post(philo->data->forks);
	ft_print_state(philo, "is sleeping");
}

void	ft_yumyum_2(t_philo *philo)
{
	sem_wait(philo->data->forks);
	ft_print_state(philo, "has taken a fork");
	sem_wait(philo->data->forks);
	ft_print_state(philo, "has taken a fork");
	philo->last_time = ft_get_time_ms() + philo->data->time_to_eat;
	sem_wait(philo->data->meal);
	philo->last_meal = ft_get_time_ms();
	sem_post(philo->data->meal);
	ft_print_state(philo, "is eating");
}
