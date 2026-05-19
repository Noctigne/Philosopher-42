/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   bonus_philosopher.h                                :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: etessoer <etessoer@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/02/20 10:25:08 by etessoer          #+#    #+#             */
/*   Updated: 2026/03/03 10:53:53 by etessoer         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef BONUS_PHILOSOPHER_H
# define BONUS_PHILOSOPHER_H
# include <stdio.h>
# include <sys/time.h>
# include <sys/wait.h>
# include <pthread.h>
# include <unistd.h>
# include <stdlib.h>
# include <semaphore.h>
# include <fcntl.h>
# include <unistd.h>
# include <signal.h>

typedef struct s_data
{
	int				nb_philo;
	int				time_to_die;
	int				time_to_eat;
	int				time_to_sleep;
	int				must_eat;
	long			start_time;
	struct s_philo	*philo;
	int				*process;
	pthread_t		*yum;
	sem_t			*forks;
	sem_t			*print;
	sem_t			*stop;
	sem_t			*meal;
	sem_t			*eaten;
	sem_t			*someone_died;
	sem_t			*finished;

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
	t_data			*data;
}	t_philo;

int		ft_atoi(const char *nptr);
int		ft_is_dead(t_philo *philo);
void	ft_yumyum(t_philo *philo);
void	ft_print_state(t_philo *philo, char *message);
void	*ft_check_death(void *arg);
void	routine(t_philo *philo);
void	ft_launch_philo(t_data *data, int id);
void	ft_create_philo(t_data *data);
t_data	*ft_init(int argc, char **argv);
long	ft_get_time_ms(void);
void	ft_one_guy(int die);
void	ft_join_all(t_data *data);
void	ft_free_all(t_data *data);
void	ft_free_all_exit(t_data *data);
void	ft_as_miam_miam_assez(t_philo *philo);
void	ft_synchro(t_philo *philo);
void	ft_yumyum_2(t_philo *philo);
void	ft_create_sem(t_data *data);
void	ft_check(t_data *data);
void	ft_kill_process(t_data *data);
void	*ft_has_yum_yum(void *arg);
void	ft_kill_sem(void);
int		ft_check_arg(int argc, char **argv);
int		ft_check_digit(char **argv);
int		ft_strisdigit(char *str);
void	ft_putendl_fd(char *s, int fd);
int		ft_strlen(char *str);

#endif