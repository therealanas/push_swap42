/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_medium.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ahoumdi <ahoumdi@student.1337.ma>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/17 15:17:10 by ahoumdi           #+#    #+#             */
/*   Updated: 2026/12/23 18:41:35 by ahoumdi          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

static int	root(int n)
{
	int	i;

	i = 1;
	while (i < n / i)
		i++;
	return (i);
}

static void	ft_get_values(t_data *data)
{
	int	rank;
	int	pos;
	int	size;

	size = data->size;
	rank = size - 1;
	while (size > 0)
	{
		pos = ft_rank_pos(data->b, rank);
		ft_to_top(data, pos, size, RB);
		ft_move(data, PA);
		size--;
		rank--;
	}
}

static void	ft_fill_chunks(t_data *data, int chunk)
{
	int	right;
	int	counter;
	int	left;

	left = 0;
	right = chunk;
	counter = 0;
	while (right <= data->size)
	{
		if (data->a->rank >= left && data->a->rank < right)
		{
			ft_move(data, PB);
			counter++;
		}
		else
			ft_move(data, RA);
		if (counter == chunk)
		{
			counter = 0;
			left += chunk;
			right += chunk;
		}
	}
	while (data->a)
		ft_move(data, PB);
}

void	ft_medium(t_data *data)
{
	int	chunk;

	chunk = root(data->size);
	ft_fill_chunks(data, chunk);
	ft_get_values(data);
}
