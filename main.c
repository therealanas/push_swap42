/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ambename <ambename@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/05 20:29:26 by ambename          #+#    #+#             */
/*   Updated: 2026/12/22 12:00:27 by ambename         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

int	main(int argc, char **argv)
{
	t_data		data;
	t_flag		requested;

	if (argc < 2)
		return (0);
	data = (t_data){0};
	argc = ft_parse_options(argc, argv, &data);
	if (argc < 2)
		ft_error(&data.a, NULL);
	ft_parse_args(argc, argv, &data.a);
	disorder(&data);
	requested = data.strategy;
	ft_sort(&data);
	if (data.benchmark)
		ft_benchmark(&data, requested);
	ft_free_stack(&data.a);
	return (0);
}
