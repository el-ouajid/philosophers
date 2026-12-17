/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   philosophers.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mel-ouaj <mel-ouaj@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/09 09:35:47 by mel-ouaj          #+#    #+#             */
/*   Updated: 2025/05/18 17:49:45 by mel-ouaj         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philosophers.h"

long	time_in_ms()
{
	struct timeval tv;

	gettimeofday(&tv, NULL);
	return (tv.tv_sec * 1000L + tv.tv_usec / 1000L);
}


void	lock_forks(t_philo *philo)
{
	if (philo->id % 2 == 0)
	{
		pthread_mutex_lock(philo->left);
		print_status(philo, "has taken a fork\n");
		pthread_mutex_lock(philo->right);
		print_status(philo, "has taken a fork\n");
	}
	else
	{
		pthread_mutex_lock(philo->right);
		print_status(philo, "has taken a fork\n");
		pthread_mutex_lock(philo->left);
		print_status(philo, "has taken a fork\n");
	}
}

void	unlock_forks(t_philo *philo)
{
	if (philo->id % 2 == 0)
	{
		pthread_mutex_unlock(philo->right);
		pthread_mutex_unlock(philo->left);
	}
	else
	{
		pthread_mutex_unlock(philo->left);
		pthread_mutex_unlock(philo->right);
	}
}

int	check_death(t_philo *philo)
{
	int	dead;

	pthread_mutex_lock(&philo->data->death_lock);
	dead = philo->data->is_dead;
	pthread_mutex_unlock(&philo->data->death_lock);
	return (dead);
}

int	check_meals(t_philo *philo)
{
	if (philo->data->must_eat && philo->meals_eaten == philo->data->num_of_times_to_eat)
	{
		pthread_mutex_lock(&philo->data->finish_lock);
		philo->data->philo_finished++;
		pthread_mutex_unlock(&philo->data->finish_lock);
		return (0);
	}
	return (1);
}

int	one_philo(t_philo *philo)
{
	if (philo->data->num_philo == 1)
	{
		pthread_mutex_lock(philo->left);
		print_status(philo, "is eating\n");
		usleep(philo->data->time_to_die * 1000);
		return (0);
	}
	return (1);
}

void	precise_sleep(long duration, t_philo *philo)
{
	long	start;

	start = time_in_ms() * 1000;
	while (1)
	{
		if (check_death(philo))
			return ;
		if ((time_in_ms() * 1000) - start >= duration)
			return ;
		usleep (100);
	}
}

void	*routines(void *args)
{
	t_philo	*philo = (t_philo *)args;

	while (1)
	{
		if (philo->id % 2 == 0)
			usleep(300);
		if (!one_philo(philo))
			return (pthread_mutex_unlock(philo->left), NULL);
		if (check_death(philo))
			return (NULL);
		print_status(philo, "is thinking\n");
		lock_forks(philo);
		if (check_death(philo))
			return (unlock_forks(philo), NULL);
		print_status(philo, "is eating\n");
		pthread_mutex_lock(&philo->data->meal_lock);
		philo->last_meal = time_in_ms();
		philo->meals_eaten++;
		pthread_mutex_unlock(&philo->data->meal_lock);
		precise_sleep(philo->data->time_to_eat * 1000, philo);
		if (!check_meals(philo))
			return (unlock_forks(philo), NULL);
		unlock_forks(philo);
		if (check_death(philo))
			return (NULL);
		print_status(philo, "is sleeping\n");
		precise_sleep(philo->data->time_to_sleep * 1000, philo);
	}
}

int	starving(t_philo *philo)
{
	long	timestamp;
	long	last_meal;
	int		i;
	
	i = 0;
	pthread_mutex_lock(&philo->data->death_lock);
	if (philo->data->is_dead)
	{
		pthread_mutex_unlock(&philo->data->death_lock);
		return (0);
	}
	pthread_mutex_unlock(&philo->data->death_lock);
	while (i < philo->data->num_philo)
	{
		pthread_mutex_lock(&philo->data->meal_lock);
		last_meal = philo[i].last_meal;
		pthread_mutex_unlock(&philo->data->meal_lock);
		if (time_in_ms() - last_meal > philo->data->time_to_die)
		{
			timestamp = time_in_ms() - philo->data->start;
			pthread_mutex_lock(&philo->data->death_lock);
			printf("%ld %d died\n", timestamp, philo[i].id);
			philo->data->is_dead = 1;
			pthread_mutex_unlock(&philo->data->death_lock);
			return (0);
		}
		i++;
	}
	return (1);
}

void	*monitoring(void *args)
{
	t_philo	*philo = (t_philo *)args;

	while (1)
	{
		if (!starving(philo))
			return (NULL);
		if (philo->data->must_eat)
		{
			pthread_mutex_lock(&philo->data->finish_lock);
			if (philo->data->num_philo == philo->data->philo_finished)
			{
				pthread_mutex_unlock(&philo->data->finish_lock);
				return (NULL);
			}
			pthread_mutex_unlock(&philo->data->finish_lock);	
		}
		usleep(100);
	}
}

int	main(int ac, char **av)
{
	pthread_t	*t;
	pthread_t	death;
	t_data		*data;
	t_philo		*philo;
	int			i;

	i = 0;
	data = malloc(sizeof(t_data));
	if (!data)
		return (0);
	memset(data, 0, sizeof(t_data));
	parsing(ac, av, data);
	struct_init(data);
	t = malloc(sizeof(pthread_t) * data->num_philo);
	if (!t)
		return (0);
	philo = malloc(sizeof(t_philo) * data->num_philo);
	if (!philo)
		return (0);
	data->start = time_in_ms();
	initialiser(philo, data);
	while (i < data->num_philo)
	{
		pthread_create(&t[i], NULL, routines, &philo[i]);
		i++;
	}
	pthread_create(&death, NULL, monitoring, philo);
	i = 0;
	while (i < data->num_philo)
	{
		pthread_join(t[i], NULL);
		i++;
	}
	pthread_join(death, NULL);
	cleanup(t, philo, data);
}
