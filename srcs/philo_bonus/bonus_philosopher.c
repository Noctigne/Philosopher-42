/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   bonus_philosopher.c                                :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: etessoer <etessoer@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/02/20 10:24:41 by etessoer          #+#    #+#             */
/*   Updated: 2026/03/03 10:52:53 by etessoer         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "bonus_philosopher.h"

int	main(int argc, char **argv)
{
	t_data	*data;

	ft_kill_sem();
	if (ft_check_arg(argc, argv))
		return (1);
	if (ft_atoi(argv[1]) == 1)
	{
		ft_one_guy(ft_atoi(argv[2]));
		return (0);
	}
	data = ft_init(argc, argv);
	ft_create_philo(data);
	pthread_create(data->yum, NULL, &ft_has_yum_yum, data);
	ft_check(data);
	waitpid(-1, NULL, 0);
	pthread_join(*data->yum, NULL);
	ft_free_all(data);
	ft_kill_sem();
	return (0);
}

void	*ft_has_yum_yum(void *arg)
{
	t_data	*data;
	int		i;

	data = (t_data *)arg;
	i = 0;
	while (i < data->nb_philo)
	{
		sem_wait(data->finished);
		i++;
	}
	sem_post(data->someone_died);
	return (NULL);
}

void	ft_check(t_data *data)
{
	sem_wait(data->someone_died);
	ft_kill_process(data);
}

void	ft_kill_process(t_data *data)
{
	int	i;

	i = 0;
	while (i < data->nb_philo)
	{
		sem_post(data->finished);
		kill(data->process[i], SIGKILL);
		i++;
	}
}

void	ft_one_guy(int die)
{	
	printf("%d %d has taken a fork\n", 0, 1);
	printf("%d %d died\n", die, 1);
}
