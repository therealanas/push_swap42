/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   checker_bonus.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ahoumdi <ahoumdi@student.1337.ma>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/21 23:01:22 by ahoumdi           #+#    #+#             */
/*   Updated: 2026/12/23 18:38:46 by ahoumdi          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "checker_bonus.h"

char	*read_ops(void)
{
	char	buffer[2];
	char	*ops;
	char	*tmp;
	ssize_t	bytes;

	ops = ft_strjoin("", "");
	if (!ops)
		return (NULL);
	bytes = read(0, buffer, 1);
	while (bytes > 0)
	{
		if (buffer[0] == '\0')
			return (free_ops(ops));
		buffer[1] = '\0';
		tmp = ft_strjoin(ops, buffer);
		free(ops);
		if (!tmp)
			return (NULL);
		ops = tmp;
		bytes = read(0, buffer, 1);
	}
	if (bytes < 0)
		return (free_ops(ops));
	return (ops);
}

int	check_ops(t_data *data, char *op)
{
	int	i;

	i = 0;
	while (i < OP_COUNT)
	{
		if (ft_strcmp(op, (char *)ft_op_name(i)) == 1)
		{
			ft_move(data, (t_op)i);
			return (1);
		}
		i++;
	}
	return (0);
}

int	exec_ops(t_data *data, char *ops)
{
	char	op[4];
	int		i;

	i = 0;
	ft_bzero(op, sizeof(op));
	if (ops == NULL)
		return (0);
	while (1)
	{
		if (*ops == '\n')
		{
			if (check_ops(data, op) == 0)
				return (0);
			ft_bzero(op, sizeof(op));
			i = 0;
		}
		else if (*ops == '\0')
			return (i == 0 || check_ops(data, op) == 1);
		else if (i < 3)
			op[i++] = *ops;
		else
			return (0);
		ops++;
	}
	return (1);
}

static void	result(t_data *data)
{
	disorder(data);
	if (data->disorder == 0 && data->b == NULL)
		write(1, "OK\n", 3);
	else
		write(1, "KO\n", 3);
}

int	main(int argc, char **argv)
{
	t_data	data;
	char	*ops;

	if (argc < 2)
		return (0);
	data = (t_data){0};
	argc = ft_parse_options(argc, argv, &data);
	if (argc < 2)
		ft_error(&data.a, NULL);
	ft_parse_args(argc, argv, &data.a);
	ops = read_ops();
	if (exec_ops(&data, ops) == 0)
	{
		ft_free_stack(&data.a);
		ft_free_stack(&data.b);
		write(2, "Error\n", 6);
		free(ops);
		exit(1);
	}
	free(ops);
	result(&data);
	ft_free_stack(&data.a);
	ft_free_stack(&data.b);
	return (0);
}
