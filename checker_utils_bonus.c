/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   checker_utils_bonus.c                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ambename <ambename@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/21 23:01:51 by ahoumdi           #+#    #+#             */
/*   Updated: 2026/12/23 07:59:45 by ambename         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "checker_bonus.h"

size_t	ft_strlen(const char *s)
{
	size_t	l;

	l = 0;
	while (*s)
	{
		l++;
		s++;
	}
	return (l);
}

char	*ft_strjoin(char const *s1, char const *s2)
{
	char	*r;
	size_t	l1;
	size_t	l2;
	size_t	i;

	i = 0;
	if (s2 == NULL || s1 == NULL)
		return (NULL);
	l1 = ft_strlen((char *) s1);
	l2 = ft_strlen((char *) s2);
	r = malloc(l1 + l2 + 1);
	if (r == NULL)
		return (NULL);
	while (i < l1)
		*(r++) = s1[i++];
	i = 0;
	while (i < l2)
		*(r++) = s2[i++];
	*r = '\0';
	return (r - (l1 + l2));
}

void	ft_bzero(void *s, size_t n)
{
	unsigned char	*p;

	p = s;
	while (n-- > 0)
		*(p++) = '\0';
}

char	*free_ops(char *ops)
{
	free(ops);
	return (NULL);
}

int	ft_check_range(long nb)
{
	if (nb > INT_MAX || nb < INT_MIN)
		return (0);
	return (1);
}
