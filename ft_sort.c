/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_sort.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ambename <ambename@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/05 20:29:26 by ambename          #+#    #+#             */
/*   Updated: 2026/12/22 12:00:08 by ambename         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

int	ft_rank_pos(t_stack *stack, int rank)
{
	int	pos;

	pos = 0;
	while (stack && stack->rank != rank)
	{
		stack = stack->next;
		pos++;
	}
	return (pos);
}

void	ft_to_top(t_data *data, int pos, int size, t_op rotate)
{
	t_op	reverse;

	reverse = RRA;
	if (rotate == RB)
		reverse = RRB;
	if (pos <= size / 2)
	{
		while (pos-- > 0)
			ft_move(data, rotate);
	}
	else
	{
		while (pos++ < size)
			ft_move(data, reverse);
	}
}

void	ft_sort(t_data *data)
{
	if (data->strategy == ADAPTIVE)
	{
		if (data->size <= 5 || data->disorder < 0.2)
			data->strategy = SIMPLE;
		else if (data->disorder < 0.5)
			data->strategy = MEDIUM;
		else
			data->strategy = COMPLEX;
	}
	if (data->disorder == 0)
		return ;
	if (data->strategy == SIMPLE)
		ft_simple(data);
	else if (data->strategy == MEDIUM)
		ft_medium(data);
	else
		ft_complex(data);
}
