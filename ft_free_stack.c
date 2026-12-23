/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_free_stack.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ambename <ambename@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/05 19:27:31 by ambename          #+#    #+#             */
/*   Updated: 2026/12/20 09:52:50 by ambename         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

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
