/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   philo_utils.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: etessoer <etessoer@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/03/01 12:14:30 by etessoer          #+#    #+#             */
/*   Updated: 2026/03/03 10:40:03 by etessoer         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philosopher.h"

void	ft_print_state(t_philo *philo, char *message)
{
	pthread_mutex_lock(&philo->data->print);
	pthread_mutex_lock(&philo->data->stop);
	if (philo->data->someone_died == 0)
		printf("%ld %d %s\n",
			ft_get_time_ms() - philo->data->start_time, philo->id, message);
	pthread_mutex_unlock(&philo->data->print);
	pthread_mutex_unlock(&philo->data->stop);
}

int	ft_isdigit(int c)
{
	if (c >= 48 && c <= 57)
		return (1);
	return (0);
}

int	ft_atoi(const char *nptr)
{
	int	i;
	int	sign;
	int	res;

	i = 0;
	res = 0;
	sign = 1;
	if (!nptr)
		return (0);
	while ((nptr[i] >= 9 && nptr[i] <= 13) || nptr[i] == 32)
		i++;
	if (nptr[i] == '-')
	{
		sign *= -1;
		i++;
	}
	else if (nptr[i] == '+')
		i++;
	while (ft_isdigit(nptr[i]))
	{
		res = res * 10;
		res += nptr[i] - '0';
		i++;
	}
	return (res * sign);
}

long	ft_get_time_ms(void)
{
	struct timeval	time;

	gettimeofday(&time, NULL);
	return ((time.tv_sec * 1000) + (time.tv_usec / 1000));
}
