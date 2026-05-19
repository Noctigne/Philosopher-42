/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   philo_yumyum.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: etessoer <etessoer@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/03/01 13:45:43 by etessoer          #+#    #+#             */
/*   Updated: 2026/03/01 13:48:50 by etessoer         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philosopher.h"

void	ft_yumyum(t_philo *philo)
{
	pthread_mutex_unlock(&philo->data->eaten);
	if (philo->id % 2 == 0)
		ft_yumyum_even(philo);
	else
		ft_yumyum_odd(philo);
	pthread_mutex_lock(&philo->data->eaten);
	philo->meals_eaten++;
	pthread_mutex_unlock(&philo->data->eaten);
	while (ft_get_time_ms() < philo->last_time)
		usleep(100);
	philo->last_time = ft_get_time_ms() + philo->data->time_to_sleep;
	if (philo->id % 2 == 0)
	{
		pthread_mutex_unlock(philo->r_fork);
		pthread_mutex_unlock(philo->l_fork);
	}
	else
	{
		pthread_mutex_unlock(philo->l_fork);
		pthread_mutex_unlock(philo->r_fork);
	}
	ft_print_state(philo, "is sleeping");
	philo->last_msg = 0;
}

void	ft_yumyum_even(t_philo *philo)
{
	pthread_mutex_lock(philo->r_fork);
	ft_print_state(philo, "has taken a fork");
	pthread_mutex_lock(philo->l_fork);
	ft_print_state(philo, "has taken a fork");
	philo->last_time = ft_get_time_ms() + philo->data->time_to_eat;
	pthread_mutex_lock(&philo->data->meal);
	philo->last_meal = ft_get_time_ms();
	pthread_mutex_unlock(&philo->data->meal);
	ft_print_state(philo, "is eating");
}

void	ft_yumyum_odd(t_philo *philo)
{
	pthread_mutex_lock(philo->l_fork);
	ft_print_state(philo, "has taken a fork");
	pthread_mutex_lock(philo->r_fork);
	ft_print_state(philo, "has taken a fork");
	philo->last_time = ft_get_time_ms() + philo->data->time_to_eat;
	pthread_mutex_lock(&philo->data->meal);
	philo->last_meal = ft_get_time_ms();
	pthread_mutex_unlock(&philo->data->meal);
	ft_print_state(philo, "is eating");
}
