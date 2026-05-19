/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   philosopher.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: etessoer <etessoer@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/02/20 10:24:41 by etessoer          #+#    #+#             */
/*   Updated: 2026/03/03 10:52:01 by etessoer         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philosopher.h"

int	main(int argc, char **argv)
{
	t_data	*data;

	if (ft_check_arg(argc, argv))
		return (1);
	if (ft_atoi(argv[1]) == 1)
	{
		ft_one_guy(ft_atoi(argv[2]));
		return (0);
	}
	data = ft_init(argc, argv);
	if (!data)
		return (1);
	ft_create_philo(data);
	ft_join_all(data);
	ft_kill_mutex(data);
	ft_free_all(data);
	return (0);
}

void	ft_one_guy(int die)
{	
	printf("%d %d has taken a fork\n", 0, 1);
	printf("%d %d died\n", die, 1);
}
