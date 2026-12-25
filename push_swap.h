/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   push_swap.h                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ambename <ambename@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/05 16:42:29 by ambename          #+#    #+#             */
/*   Updated: 2026/12/25 08:29:32 by ahoumdi          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef PUSH_SWAP_H
# define PUSH_SWAP_H

# include <stdlib.h>
# include <unistd.h>
# include <limits.h>

typedef struct s_stack
{
	int				value;
	struct s_stack	*next;
	int				rank;
}	t_stack;

typedef enum e_flag
{
	ADAPTIVE,
	SIMPLE,
	MEDIUM,
	COMPLEX
}	t_flag;

typedef enum e_op
{
	SA,
	SB,
	SS,
	PA,
	PB,
	RA,
	RB,
	RR,
	RRA,
	RRB,
	RRR,
	OP_COUNT
}	t_op;

typedef struct s_data
{
	t_stack			*a;
	t_stack			*b;
	t_flag			strategy;
	int				benchmark;
	int				size;
	double			disorder;
	unsigned long	count[OP_COUNT];
}	t_data;

char		**ft_split(char *str);
void		ft_parse_args(int argc, char **argv, t_stack **a);
void		ft_process(char **split_args, t_stack **a);
t_stack		*ft_lstnew(int content);
void		ft_lstadd_back(t_stack **lst, t_stack *new);
t_stack		*ft_lstlast(t_stack *lst);
void		ft_free_stack(t_stack **s);
void		ft_free_split(char **split_args);
void		ft_error(t_stack **a, char **split_args);
int			ft_check_range(long nb);
int			ft_check_duplicate(t_stack *a, int nb);
long		ft_atoi(const char *nptr);
int			is_space(char str);
int			ft_check_number(char *str);
int			ft_parse_options(int argc, char **argv, t_data *data);
void		disorder(t_data *data);
const	char	*ft_op_name(t_op op);
void		ft_move(t_data *data, t_op op);
void		ft_to_top(t_data *data, int pos, int size, t_op rotate);
int			ft_rank_pos(t_stack *stack, int rank);
void		ft_sort(t_data *data);
void		ft_simple(t_data *data);
void		ft_benchmark(t_data *data, t_flag requested);
void		ft_putstr(const char *str);
void		ft_putchar(char c);
void		ft_putnbr(long nb);
void		ft_medium(t_data *data);
void		ft_complex(t_data *data);

#endif
