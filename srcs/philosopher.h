/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   philosopher.h                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: etessoer <etessoer@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/02/20 10:25:08 by etessoer          #+#    #+#             */
/*   Updated: 2026/03/03 10:53:38 by etessoer         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef PHILOSOPHER_H
# define PHILOSOPHER_H
# include <stdio.h>
# include <sys/time.h>
# include <pthread.h>
# include <unistd.h>
# include <stdlib.h>

typedef struct s_data
{
	int				nb_philo;
	int				time_to_die;
	int				time_to_eat;
	int				time_to_sleep;
	int				must_eat;
	long			start_time;
	int				finished;
	struct s_philo	*philo;
	pthread_t		*thread;
	pthread_t		*death_thread;
	pthread_mutex_t	*forks;
	pthread_mutex_t	print;
	pthread_mutex_t	wait;
	pthread_mutex_t	stop;
	pthread_mutex_t	meal;
	pthread_mutex_t	eaten;
	int				someone_died;

}	t_data;

typedef struct s_philo
{
	int				id;
	int				meals_eaten;
	long			last_time;
	int				finished;
	long			last_meal;
	int				last_msg;
	pthread_t		*death_thread;
	pthread_mutex_t	*r_fork;
	pthread_mutex_t	*l_fork;
	t_data			*data;
}	t_philo;

int		ft_atoi(const char *nptr);
int		ft_is_dead(t_philo *philo);
void	ft_yumyum(t_philo *philo);
void	ft_print_state(t_philo *philo, char *message);
void	*ft_check_death(void *arg);
void	*routine(void *arg);
void	ft_launch_philo(t_data *data, int id);
void	ft_create_philo(t_data *data);
void	ft_create_mutex(t_data *data);
t_data	*ft_init(int argc, char **argv);
long	ft_get_time_ms(void);
void	ft_one_guy(int die);
void	ft_kill_mutex(t_data *data);
void	ft_join_all(t_data *data);
void	ft_free_all(t_data *data);
void	ft_as_miam_miam_assez(t_philo *philo);
int		ft_this_is_the_end(t_philo *philo);
void	ft_synchro(t_philo *philo);
void	ft_yumyum_even(t_philo *philo);
void	ft_yumyum_odd(t_philo *philo);
int		ft_check_arg(int argc, char **argv);
int		ft_check_digit(char **argv);
int		ft_strisdigit(char *str);
void	ft_putendl_fd(char *s, int fd);
int		ft_strlen(char *str);

#endif