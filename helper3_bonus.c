/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   helper3_bonus.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ahoumdi <ahoumdi@student.1337.ma>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/21 23:01:22 by ahoumdi           #+#    #+#             */
/*   Updated: 2026/12/23 18:40:46 by ahoumdi          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "checker_bonus.h"

t_stack	*ft_lstlast(t_stack *lst)
{
	if (!lst)
		return (NULL);
	while (lst->next)
	{
		lst = lst->next;
	}
	return (lst);
}

void	ft_lstadd_back(t_stack **lst, t_stack *new)
{
	t_stack	*p;

	if (!lst || !new)
		return ;
	if (!*(lst))
		*lst = new;
	else
	{
		p = ft_lstlast(*lst);
		p->next = new;
	}
}

t_stack	*ft_lstnew(int content)
{
	t_stack	*p;

	p = malloc(sizeof(t_stack));
	if (!p)
		return (NULL);
	p->value = content;
	p->next = NULL;
	return (p);
}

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
