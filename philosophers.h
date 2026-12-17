/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   philosophers.h                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mel-ouaj <mel-ouaj@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/09 09:35:35 by mel-ouaj          #+#    #+#             */
/*   Updated: 2025/05/18 12:20:41 by mel-ouaj         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

# ifndef	PHILOSOPHERS_H
# define	PHILOSOPHERS_H

# include <pthread.h>
# include <stdio.h>
# include <unistd.h>
# include <stdlib.h>
# include <string.h>
# include <limits.h>
# include <sys/time.h>

typedef struct s_data
{
	long			start;
	int				philo_finished;
	int				must_eat;
	int				is_dead;
	int				num_philo;
	int				time_to_die;
	int				time_to_eat;
	int				time_to_sleep;
	int				num_of_times_to_eat;
	pthread_mutex_t	*lock;
	pthread_mutex_t	death_lock;
	pthread_mutex_t	meal_lock;
	pthread_mutex_t	finish_lock;
	pthread_mutex_t	print_lock;
}t_data;

typedef struct s_philo
{
	int				id;
	long			last_meal;
	int				meals_eaten;
	pthread_mutex_t	*left;
	pthread_mutex_t	*right;
	t_data			*data;
}t_philo;

void	 struct_init(t_data *data);
int		ft_atoi(const char *str);
void	parsing(int ac, char **av, t_data *data);
long	time_in_ms();
void	*routines(void *args);
void	initialiser(t_philo *philo, t_data *data);
void	print_status(t_philo *philo, char *msg);
void    cleanup(pthread_t *t, t_philo *philo, t_data *data);

#endif