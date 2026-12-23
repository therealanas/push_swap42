/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_error.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ambename <ambename@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/05 19:32:57 by ambename          #+#    #+#             */
/*   Updated: 2026/12/14 11:39:09 by ambename         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

void	ft_error(t_stack **a, char **split_args)
{
	ft_free_stack(a);
	ft_free_split(split_args);
	write(2, "Error\n", 6);
	exit(1);
}
