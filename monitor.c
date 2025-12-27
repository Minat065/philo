/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   monitor.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mirokugo <mirokugo@student.42tokyo.jp>     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/12/24 00:07:59 by mirokugo          #+#    #+#             */
/*   Updated: 2025/12/24 00:08:03 by mirokugo         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philo.h"

static int	check_philo_death(t_data *data, int i)
{
	long long	time_since_meal;

	pthread_mutex_lock(&data->meal_mutex);
	time_since_meal = get_time() - data->philos[i].last_meal_time;
	pthread_mutex_unlock(&data->meal_mutex);
	if (time_since_meal > data->time_to_die)
	{
		pthread_mutex_lock(&data->death_mutex);
		data->someone_died = 1;
		pthread_mutex_unlock(&data->death_mutex);
		pthread_mutex_lock(&data->print_mutex);
		printf("%lld %d died\n", get_elapsed_time(data), data->philos[i].id);
		pthread_mutex_unlock(&data->print_mutex);
		return (1);
	}
	return (0);
}

static int	check_all_ate(t_data *data)
{
	int	i;
	int	finished;
	int	meals;

	if (data->must_eat_count == -1)
		return (0);
	finished = 0;
	i = 0;
	while (i < data->num_philos)
	{
		pthread_mutex_lock(&data->meal_mutex);
		meals = data->philos[i].meals_eaten;
		pthread_mutex_unlock(&data->meal_mutex);
		if (meals >= data->must_eat_count)
			finished++;
		i++;
	}
	if (finished == data->num_philos)
	{
		pthread_mutex_lock(&data->death_mutex);
		data->all_ate = 1;
		pthread_mutex_unlock(&data->death_mutex);
		return (1);
	}
	return (0);
}

static void	monitor_philos(t_data *data)
{
	int	i;

	while (1)
	{
		i = 0;
		while (i < data->num_philos)
		{
			if (check_philo_death(data, i))
				return ;
			i++;
		}
		if (check_all_ate(data))
			return ;
		usleep(1000);
	}
}

int	start_simulation(t_data *data)
{
	int	i;

	data->start_time = get_time();
	i = 0;
	while (i < data->num_philos)
	{
		data->philos[i].last_meal_time = data->start_time;
		if (pthread_create(&data->philos[i].thread, NULL,
				philo_routine, &data->philos[i]) != 0)
			return (FAILURE);
		i++;
	}
	monitor_philos(data);
	i = 0;
	while (i < data->num_philos)
	{
		pthread_join(data->philos[i].thread, NULL);
		i++;
	}
	return (SUCCESS);
}
