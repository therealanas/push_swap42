/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_atoi.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ambename <ambename@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/05 16:55:41 by ambename          #+#    #+#             */
/*   Updated: 2026/12/18 14:00:45 by ambename         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

static int	check_overflow(long res, int digit)
{
	if ((res > LONG_MAX / 10) || (res == LONG_MAX / 10 && digit > 7))
		return (1);
	return (0);
}

long	ft_atoi(const char *nptr)
{
	int		i;
	long	res;
	int		signe;

	signe = 1;
	res = 0;
	i = 0;
	while ((nptr[i] >= '\t' && nptr[i] <= '\r') || nptr[i] == ' ')
		i++;
	if (nptr[i] == '-' || nptr[i] == '+')
	{
		if (nptr[i] == '-')
			signe *= -1;
		i++;
	}
	while (nptr[i] >= '0' && nptr[i] <= '9')
	{
		if (check_overflow(res, nptr[i] - '0') && signe == 1)
			return (LONG_MAX);
		if (check_overflow(res, nptr[i] - '0') && signe == -1)
			return (LONG_MIN);
		res = res * 10 + (nptr[i] - '0');
		i++;
	}
	return (res * signe);
}
