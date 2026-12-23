/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_split_bonus.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ahoumdi <ahoumdi@student.1337.ma>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/21 23:01:22 by ahoumdi           #+#    #+#             */
/*   Updated: 2026/12/23 18:40:33 by ahoumdi          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "checker_bonus.h"

static int	count_words(char *str)
{
	int	count;

	count = 0;
	while (*str)
	{
		while (*str && is_space(*str))
			str++;
		if (*str)
			count++;
		while (*str && !(is_space(*str)))
			str++;
	}
	return (count);
}

static char	*copy(char *str)
{
	char	*cpy;
	int		len;
	int		i;

	i = 0;
	len = 0;
	while (str[len] && !(is_space(str[len])))
		len++;
	cpy = malloc(len + 1);
	if (!cpy)
		return (NULL);
	while (i < len)
	{
		cpy[i] = str[i];
		i++;
	}
	cpy[i] = '\0';
	return (cpy);
}

static void	free_split(char **split, int i)
{
	while (i > 0)
		free(split[--i]);
	free(split);
}

static int	fill_split(char *str, char **split, int *i)
{
	while (*str)
	{
		while (*str && is_space(*str))
			str++;
		if (*str)
		{
			split[*i] = copy(str);
			if (!split[*i])
			{
				free_split(split, *i);
				return (0);
			}
			(*i)++;
		}
		while (*str && !(is_space(*str)))
			str++;
	}
	return (1);
}

char	**ft_split(char *str)
{
	int		i;
	int		words_len;
	char	**split;

	i = 0;
	words_len = count_words(str);
	split = malloc((words_len + 1) * sizeof(char *));
	if (!split)
		return (NULL);
	if (fill_split(str, split, &i) == 0)
		return (NULL);
	split[i] = NULL;
	return (split);
}
