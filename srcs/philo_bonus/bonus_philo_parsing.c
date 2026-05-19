/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   bonus_philo_parsing.c                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: etessoer <etessoer@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/03/03 10:50:31 by etessoer          #+#    #+#             */
/*   Updated: 2026/03/03 10:56:26 by etessoer         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "bonus_philosopher.h"

int	ft_check_arg(int argc, char **argv)
{
	int	nb_philo;
	int	die;
	int	eat;
	int	sleep;
	int	must;

	if (argc < 5 || argc > 6)
		return (ft_putendl_fd("Philo : Invalid number of arguments", 2), 1);
	nb_philo = ft_atoi(argv[1]);
	die = ft_atoi(argv[2]);
	eat = ft_atoi(argv[3]);
	sleep = ft_atoi(argv[4]);
	if (ft_check_digit(argv))
		return (1);
	if (argc == 6)
	{
		must = ft_atoi(argv[5]);
		if (must <= 0)
			return (ft_putendl_fd("Philo : Values must be posisitive", 2), 1);
	}
	if (nb_philo <= 0 || die <= 0 || eat <= 0 || sleep <= 0)
		return (ft_putendl_fd("Philo : Values must be posisitive", 2), 1);
	return (0);
}

int	ft_check_digit(char **argv)
{
	int	i;

	i = 1;
	while (argv[i])
	{
		if (!ft_strisdigit(argv[i]))
			return (ft_putendl_fd("Philo : Values must be integers", 2), 1);
		i++;
	}
	return (0);
}

int	ft_strisdigit(char *str)
{
	int	i;

	i = 0;
	if (str && (str[i] == '+' || str[i] == '-'))
		i++;
	while (str && str[i])
	{
		if (!(str[i] >= '0' && str[i] <= '9'))
			return (0);
		i++;
	}
	return (1);
}

void	ft_putendl_fd(char *s, int fd)
{
	if (write(fd, s, ft_strlen(s)) == -1)
		return ;
	if (write(fd, "\n", 1))
		return ;
}

int	ft_strlen(char *str)
{
	int	i;

	i = 0;
	while (str[i])
		i++;
	return (i);
}
