/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parsing.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mel-ouaj <mel-ouaj@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/09 14:18:11 by mel-ouaj          #+#    #+#             */
/*   Updated: 2025/05/18 12:22:50 by mel-ouaj         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philosophers.h"

void	ft_error(char *str)
{
	printf("%s", str);
	exit(1);
}

void    struct_init(t_data *data)
{
	int	i;

	i = 0;
	data->lock = malloc(sizeof(pthread_mutex_t) * data->num_philo);
	while (i < data->num_philo)
    {
        pthread_mutex_init(&data->lock[i], NULL);
        i++;
    }
	pthread_mutex_init(&data->death_lock, NULL);
	pthread_mutex_init(&data->meal_lock, NULL);
	pthread_mutex_init(&data->finish_lock, NULL);
	pthread_mutex_init(&data->print_lock, NULL);
}

void	initialiser(t_philo *philo, t_data *data)
{
	int	i;

	i = 0;
	while (i < data->num_philo)
	{
		philo[i].id = i + 1;
		philo[i].data = data;
		// data->start = time_in_ms();
		philo[i].last_meal = time_in_ms();
		philo[i].left = &data->lock[i];
		philo[i].right = &data->lock[(i + 1) % data->num_philo];
		i++;
	}
}

void	parsing(int ac, char **av, t_data *data)
{
    if (ac < 5 || ac > 6)
        ft_error("Error, Incorrect number of arguments!\n");
    data->num_philo = ft_atoi(av[1]);
    data->time_to_die = ft_atoi(av[2]);
    data->time_to_eat = ft_atoi(av[3]);
    data->time_to_sleep = ft_atoi(av[4]);
    if (ac == 6)
	{
        data->num_of_times_to_eat = ft_atoi(av[5]);
		data->must_eat = 1;
	}
    else
		data->num_of_times_to_eat = -1;
	if (data->num_philo < 1 || data->time_to_die < 1 || data->time_to_eat < 1
		|| data->time_to_sleep < 1 || (ac == 6 && data->num_of_times_to_eat < 1))
		ft_error("Error, Invalid arguments!\n");
}

void	print_status(t_philo *philo, char *msg)
{
	long	timestamp;

	pthread_mutex_lock(&philo->data->death_lock);
	if (!philo->data->is_dead)
	{
		timestamp = time_in_ms() - philo->data->start;
		pthread_mutex_lock(&philo->data->print_lock);
		printf("%ld %d %s", timestamp, philo->id, msg);
		pthread_mutex_unlock(&philo->data->print_lock);
	}
	pthread_mutex_unlock(&philo->data->death_lock);
}