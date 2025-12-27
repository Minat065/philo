/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   time.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mirokugo <mirokugo@student.42tokyo.jp>     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/12/24 00:07:59 by mirokugo          #+#    #+#             */
/*   Updated: 2025/12/24 00:08:03 by mirokugo         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philo.h"

long long	get_time(void)
{
	struct timeval	tv;

	gettimeofday(&tv, NULL);
	return ((long long)(tv.tv_sec * 1000) + (tv.tv_usec / 1000));
}

long long	get_elapsed_time(t_data *data)
{
	return (get_time() - data->start_time);
}

static int	check_death(t_data *data)
{
	int	died;

	pthread_mutex_lock(&data->death_mutex);
	died = data->someone_died;
	pthread_mutex_unlock(&data->death_mutex);
	return (died);
}

void	ft_usleep(long long ms, t_data *data)
{
	long long	start;

	start = get_time();
	while ((get_time() - start) < ms)
	{
		if (check_death(data))
			break ;
		usleep(100);
	}
}
