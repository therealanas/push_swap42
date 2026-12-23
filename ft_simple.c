/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_simple.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ambename <ambename@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/09 20:29:26 by ambename          #+#    #+#             */
/*   Updated: 2026/12/22 11:59:56 by ambename         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

static void	ft_sort_three(t_data *data, int size)
{
	int	first;
	int	second;
	int	third;

	first = data->a->value;
	second = data->a->next->value;
	if (size == 3)
	{
		third = data->a->next->next->value;
		if (first > second && first > third)
			ft_move(data, RA);
		else if (second > first && second > third)
			ft_move(data, RRA);
	}
	if (data->a->value > data->a->next->value)
		ft_move(data, SA);
}

void	ft_simple(t_data *data)
{
	int	size;
	int	rank;

	size = data->size;
	rank = 0;
	while (size > 3)
	{
		ft_to_top(data, ft_rank_pos(data->a, rank), size, RA);
		ft_move(data, PB);
		rank++;
		size--;
	}
	ft_sort_three(data, size);
	while (data->b)
		ft_move(data, PA);
}
