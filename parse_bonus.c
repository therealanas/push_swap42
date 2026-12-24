/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parse_bonus.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ahoumdi <ahoumdi@student.1337.ma>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/21 23:01:22 by ahoumdi           #+#    #+#             */
/*   Updated: 2026/12/24 15:44:46 by ahoumdi          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "checker_bonus.h"

void	ft_process(char **split_args, t_stack **a)
{
	int		j;
	long	nbr;
	t_stack	*ptr;

	j = 0;
	while (split_args[j])
	{
		if (!ft_check_number(split_args[j]))
			ft_error(a, split_args);
		nbr = ft_atoi(split_args[j]);
		if (!ft_check_range(nbr))
			ft_error(a, split_args);
		if (ft_check_duplicate(*a, (int)nbr))
			ft_error(a, split_args);
		ptr = ft_lstnew((int)nbr);
		if (ptr == NULL)
			ft_error(a, split_args);
		else
			ft_lstadd_back(a, ptr);
		j++;
	}
}

void	ft_parse_args(int argc, char **argv, t_stack **a)
{
	int		i;
	char	**split_args;

	i = 1;
	while (i < argc)
	{
		split_args = ft_split(argv[i]);
		if (!split_args || split_args[0] == NULL)
			ft_error(a, split_args);
		ft_process(split_args, a);
		ft_free_split(split_args);
		i++;
	}
}

int	ft_strcmp(char *arg, char *flag)
{
	while (*arg && *arg == *flag)
	{
		arg++;
		flag++;
	}
	return (*arg == *flag);
}
