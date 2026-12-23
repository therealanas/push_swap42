/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_disorder.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ambename <ambename@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/05 20:29:26 by ambename          #+#    #+#             */
/*   Updated: 2026/12/22 11:58:54 by ambename         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

static int	ft_lstsize(t_stack *lst)
{
	int	i;

	i = 0;
	while (lst)
	{
		lst->rank = 0;
		lst = lst->next;
		i++;
	}
	return (i);
}

static long long	ft_inversions(t_stack *a)
{
	t_stack		*j;
	long long	cnt;

	cnt = 0;
	while (a)
	{
		j = a->next;
		while (j)
		{
			if (a->value > j->value)
			{
				a->rank++;
				cnt++;
			}
			else
				j->rank++;
			j = j->next;
		}
		a = a->next;
	}
	return (cnt);
}

void	disorder(t_data *dis)
{
	long long	inversion;
	double		pairs;

	dis->size = ft_lstsize(dis->a);
	inversion = ft_inversions(dis->a);
	pairs = (double)dis->size * (dis->size - 1) / 2;
	if (pairs == 0)
	{
		dis->disorder = 0;
		return ;
	}
	if (pairs > 0)
		dis->disorder = inversion / pairs;
}
