/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_complex.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ahoumdi <ahoumdi@student.1337.ma>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/19 09:21:37 by ahoumdi           #+#    #+#             */
/*   Updated: 2026/12/24 15:58:14 by ahoumdi          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

static int	ft_pow(int num, int pow)
{
	int	res;

	res = num;
	while (pow-- > 1)
		res *= num;
	return (res);
}

static int	get_max_bit(int num)
{
	int	i;
	int	max;

	i = 1;
	max = 0;
	while (max < num)
		max = ft_pow(2, i++);
	return (i - 1);
}

void	ft_complex(t_data *data)
{
	unsigned int	mask;
	int				shift;
	int				size;
	int				max_shifts;

	max_shifts = get_max_bit(data->size);
	shift = 0;
	mask = 1;
	while (shift < max_shifts)
	{
		size = data->size;
		while (size-- > 0)
		{
			if (!(data->a->rank & mask))
				ft_move(data, PB);
			else
				ft_move(data, RA);
		}
		while (data->b != NULL)
			ft_move(data, PA);
		mask <<= 1;
		shift++;
	}
}
