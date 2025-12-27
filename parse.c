/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parse.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mirokugo <mirokugo@student.42tokyo.jp>     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/12/24 00:07:59 by mirokugo          #+#    #+#             */
/*   Updated: 2025/12/24 00:08:03 by mirokugo         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philo.h"

static int	validate_args(t_data *data)
{
	if (data->num_philos < 1)
		return (FAILURE);
	if (data->time_to_die < 1)
		return (FAILURE);
	if (data->time_to_eat < 1)
		return (FAILURE);
	if (data->time_to_sleep < 1)
		return (FAILURE);
	if (data->must_eat_count != -1 && data->must_eat_count < 1)
		return (FAILURE);
	return (SUCCESS);
}

int	parse_args(int argc, char **argv, t_data *data)
{
	if (argc != 5 && argc != 6)
	{
		printf("Usage: ./philo num time_to_die time_to_eat time_to_sleep ");
		printf("[must_eat]\n");
		return (FAILURE);
	}
	if (ft_atoi_safe(argv[1], &data->num_philos) == FAILURE)
		return (FAILURE);
	if (ft_atoi_safe(argv[2], &data->time_to_die) == FAILURE)
		return (FAILURE);
	if (ft_atoi_safe(argv[3], &data->time_to_eat) == FAILURE)
		return (FAILURE);
	if (ft_atoi_safe(argv[4], &data->time_to_sleep) == FAILURE)
		return (FAILURE);
	data->must_eat_count = -1;
	if (argc == 6)
	{
		if (ft_atoi_safe(argv[5], &data->must_eat_count) == FAILURE)
			return (FAILURE);
	}
	return (validate_args(data));
}
