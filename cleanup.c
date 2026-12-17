/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   cleanup.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mel-ouaj <mel-ouaj@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/10 12:49:56 by mel-ouaj          #+#    #+#             */
/*   Updated: 2025/05/12 11:34:37 by mel-ouaj         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philosophers.h"

void    cleanup(pthread_t *t, t_philo *philo, t_data *data)
{
    int i;

    i = 0;
    while (i < data->num_philo)
    {
        pthread_mutex_destroy(&data->lock[i]);
        i++;
    }
    pthread_mutex_destroy(&data->death_lock);
    pthread_mutex_destroy(&data->meal_lock);
    pthread_mutex_destroy(&data->finish_lock);
    free(data->lock);
    free(philo);
    free(data);
    free(t);
}