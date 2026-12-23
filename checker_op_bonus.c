/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   checker_op_bonus.c                                 :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ahoumdi <ahoumdi@student.1337.ma>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/21 23:01:51 by ahoumdi           #+#    #+#             */
/*   Updated: 2026/12/23 18:40:07 by ahoumdi          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "checker_bonus.h"

const char	*ft_op_name(t_op op)
{
	const char	*names[OP_COUNT] = {"sa", "sb", "ss", "pa", "pb", "ra",
		"rb", "rr", "rra", "rrb", "rrr"};

	return (names[op]);
}

static void	ft_swap(t_stack **stack)
{
	t_stack	*first;

	if (!*stack || !(*stack)->next)
		return ;
	first = *stack;
	*stack = first->next;
	first->next = (*stack)->next;
	(*stack)->next = first;
}

static void	ft_push(t_stack **from, t_stack **to)
{
	t_stack	*first;

	if (!*from)
		return ;
	first = *from;
	*from = first->next;
	first->next = *to;
	*to = first;
}

static void	ft_rotate(t_stack **stack, int reverse)
{
	t_stack	*node;

	if (!*stack || !(*stack)->next)
		return ;
	if (reverse)
	{
		node = *stack;
		while (node->next->next)
			node = node->next;
		node->next->next = *stack;
		*stack = node->next;
		node->next = NULL;
	}
	else
	{
		node = *stack;
		*stack = node->next;
		node->next = NULL;
		ft_lstadd_back(stack, node);
	}
}

void	ft_move(t_data *data, t_op op)
{
	if (op == SA || op == SS)
		ft_swap(&data->a);
	if (op == SB || op == SS)
		ft_swap(&data->b);
	if (op == PA)
		ft_push(&data->b, &data->a);
	if (op == PB)
		ft_push(&data->a, &data->b);
	if (op == RA || op == RR || op == RRA || op == RRR)
		ft_rotate(&data->a, op == RRA || op == RRR);
	if (op == RB || op == RR || op == RRB || op == RRR)
		ft_rotate(&data->b, op == RRB || op == RRR);
	data->count[op]++;
}
