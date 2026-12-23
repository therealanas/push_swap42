/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_parse_args.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ambename <ambename@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/05 19:56:03 by ambename          #+#    #+#             */
/*   Updated: 2026/12/22 11:59:42 by ambename         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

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

static int	ft_strcmp(char *arg, char *flag)
{
	while (*arg && *arg == *flag)
	{
		arg++;
		flag++;
	}
	return (*arg == *flag);
}

static t_flag	ft_strategy(char *arg, int used, t_data *data)
{
	if (used)
		ft_error(&data->a, NULL);
	if (ft_strcmp(arg, "--simple"))
		return (SIMPLE);
	if (ft_strcmp(arg, "--medium"))
		return (MEDIUM);
	if (ft_strcmp(arg, "--complex"))
		return (COMPLEX);
	if (ft_strcmp(arg, "--adaptive"))
		return (ADAPTIVE);
	ft_error(&data->a, NULL);
	return (ADAPTIVE);
}

int	ft_parse_options(int argc, char **argv, t_data *data)
{
	int	i;
	int	next;
	int	has_strategy;

	i = 0;
	next = 1;
	has_strategy = 0;
	while (++i < argc)
	{
		if (ft_strcmp(argv[i], "--bench"))
		{
			if (data->benchmark)
				ft_error(&data->a, NULL);
			data->benchmark = 1;
		}
		else if (argv[i][0] == '-' && argv[i][1] == '-')
			data->strategy = ft_strategy(argv[i], has_strategy++, data);
		else
			argv[next++] = argv[i];
	}
	argv[next] = NULL;
	return (next);
}
