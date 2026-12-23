/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_benchmark.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ambename <ambename@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/05 20:29:26 by ambename          #+#    #+#             */
/*   Updated: 2026/12/22 11:58:19 by ambename         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

static void	ft_print_disorder(double disorder)
{
	int	percent;

	percent = (int)(disorder * 10000);
	ft_putstr("[bench] disorder: ");
	ft_putnbr(percent / 100);
	ft_putstr(".");
	if (percent % 100 < 10)
		ft_putstr("0");
	ft_putnbr(percent % 100);
	ft_putstr("%\n");
}

static void	ft_print_strategy(t_flag selected, t_flag requested)
{
	const char	*names[4] = {"Adaptive", "Simple", "Medium", "Complex"};
	const char	*bounds[4] = {"", "O(n^2)", "O(n sqrt(n))", "O(n log n)"};

	ft_putstr("[bench] strategy: ");
	ft_putstr(names[requested]);
	ft_putstr(" / ");
	ft_putstr(bounds[selected]);
	ft_putstr("\n");
}

void	ft_benchmark(t_data *data, t_flag requested)
{
	t_op			op;
	unsigned long	total;

	ft_print_disorder(data->disorder);
	ft_print_strategy(data->strategy, requested);
	total = 0;
	op = SA;
	while (op < OP_COUNT)
		total += data->count[op++];
	ft_putstr("[bench] total_ops: ");
	ft_putnbr(total);
	op = SA;
	while (op < OP_COUNT)
	{
		if (op == SA || op == RA)
			ft_putstr("\n[bench] ");
		else
			ft_putstr("  ");
		ft_putstr(ft_op_name(op));
		ft_putstr(": ");
		ft_putnbr(data->count[op++]);
	}
	ft_putstr("\n");
}
