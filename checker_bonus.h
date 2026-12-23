/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   checker_bonus.h                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ahoumdi <ahoumdi@student.1337.ma>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/21 23:01:22 by ahoumdi           #+#    #+#             */
/*   Updated: 2026/12/23 18:39:45 by ahoumdi          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef CHECKER_BONUS_H
# define CHECKER_BONUS_H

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
const char	*ft_op_name(t_op op);
void		ft_move(t_data *data, t_op op);
int			check_ops(t_data *data, char *op);
char		*read_ops(void);
int			exec_ops(t_data *data, char *ops);
char		*ft_strjoin(char const *s1, char const *s2);
size_t		ft_strlen(const char *s);
void		ft_bzero(void *s, size_t n);
int			ft_strcmp(char *arg, char *flag);
char		*free_ops(char *ops);

#endif
