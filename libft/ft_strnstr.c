/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_strnstr.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: skirwan <marvin@42.fr>                     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/12/10 10:31:52 by skirwan           #+#    #+#             */
/*   Updated: 2024/12/15 19:47:42 by skirwan          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"

char	*ft_strnstr(const char *big, const char *little, size_t len)
{
	size_t	i;
	size_t	ii;

	ii = 0;
	if (little[0] == '\0')
		return ((char *)big);
	while (len && big[ii])
	{
		i = 0;
		while ((big[ii + i] == little[i]) && big[ii + i] && (len >= (ii + i)))
			i++;
		if (little[i] == '\0' && (len >= (ii + i)))
			return ((char *)big + ii);
		ii++;
	}
	return (NULL);
}
