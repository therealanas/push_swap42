/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   helper2_bonus.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ambename <ambename@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/21 23:01:22 by ahoumdi           #+#    #+#             */
/*   Updated: 2026/12/22 23:02:39 by ambename         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "checker_bonus.h"

void	ft_error(t_stack **a, char **split_args)
{
	ft_free_stack(a);
	ft_free_split(split_args);
	write(2, "Error\n", 6);
	exit(1);
}

void	ft_free_stack(t_stack **s)
{
	t_stack	*current;
	t_stack	*next_node;

	if (!s || !*s)
		return ;
	current = *s;
	while (current != NULL)
	{
		next_node = current->next;
		free(current);
		current = next_node;
	}
	*s = NULL;
}

int	ft_check_duplicate(t_stack *a, int nb)
{
	while (a)
	{
		if (a->value == nb)
			return (1);
		a = a->next;
	}
	return (0);
}

static int	ft_isdigit(char c)
{
	return (c >= '0' && c <= '9');
}

int	ft_check_number(char *str)
{
	int	i;

	i = 0;
	if (!str || !str[0])
		return (0);
	if (str[0] == '-' || str[0] == '+')
	{
		if (!ft_isdigit(str[i + 1]))
			return (0);
		i++;
	}
	while (str[i])
	{
		if (!ft_isdigit(str[i]))
			return (0);
		i++;
	}
	return (1);
}
