/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   utils.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mirokugo <mirokugo@student.42tokyo.jp>     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/12/24 00:07:59 by mirokugo          #+#    #+#             */
/*   Updated: 2025/12/24 00:08:03 by mirokugo         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philo.h"
#include <limits.h>

static int	is_digit(char c)
{
	return (c >= '0' && c <= '9');
}

int	ft_atoi_safe(const char *str, int *result)
{
	long long	num;
	int			i;

	if (!str || !str[0])
		return (FAILURE);
	i = 0;
	while (str[i] == ' ' || (str[i] >= 9 && str[i] <= 13))
		i++;
	if (str[i] == '+')
		i++;
	if (!is_digit(str[i]))
		return (FAILURE);
	num = 0;
	while (is_digit(str[i]))
	{
		num = num * 10 + (str[i] - '0');
		if (num > INT_MAX)
			return (FAILURE);
		i++;
	}
	if (str[i] != '\0')
		return (FAILURE);
	*result = (int)num;
	return (SUCCESS);
}

void	print_status(t_philo *philo, char *status)
{
	long long	time;

	pthread_mutex_lock(&philo->data->death_mutex);
	if (!philo->data->someone_died)
	{
		time = get_elapsed_time(philo->data);
		pthread_mutex_lock(&philo->data->print_mutex);
		printf("%lld %d %s\n", time, philo->id, status);
		pthread_mutex_unlock(&philo->data->print_mutex);
	}
	pthread_mutex_unlock(&philo->data->death_mutex);
}
