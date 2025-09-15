/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   exit_handling.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: skirwan <skirwan@student.42london.com>     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/08 12:53:37 by skirwan           #+#    #+#             */
/*   Updated: 2025/04/11 18:33:16 by skirwan          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "pipex.h"

void	exit_conditionally(int exit_flag, t_allocations *allocations)
{
	if (exit_flag < 0)
		check_flag(exit_flag, allocations);
	(free_list(allocations->list), free(allocations->inputs));
	(free_pipes(allocations->pipe_array), free(allocations));
	exit(exit_flag);
}

void	free_list(t_list **list)
{
	int		i;
	t_list	*ptr;

	ptr = *list;
	while (ptr != NULL)
	{
		i = 0;
		while (((char **)ptr->content)[i])
		{
			free(((char **)ptr->content)[i]);
			i++;
		}
		free((char **)ptr->content);
		ptr = ptr->next;
		free(*list);
		*list = ptr;
	}
	free(list);
}

void	free_pipes(int **pipe_array)
{
	int	i;

	i = 0;
	while (pipe_array[i])
	{
		free(pipe_array[i]);
		i++;
	}
	free(pipe_array);
}

void	check_flag(int exit_flag, t_allocations *allocations)
{
	if (exit_flag == -1)
		perror(NULL);
	if (exit_flag == -2)
		perror("Error : Insufficient memory to create pipes");
	if (exit_flag == -3 || exit_flag == -5)
		(free_pipes(allocations->pipe_array), perror(NULL));
	if (exit_flag == -4)
		free_pipes(allocations->pipe_array);
	(free(allocations->inputs), free_list(allocations->list));
	free(allocations);
	exit(EXIT_FAILURE);
}
