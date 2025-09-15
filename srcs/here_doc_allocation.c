/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   here_doc_allocation.c                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: skirwan <skirwan@student.42london.com>     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/22 11:48:31 by skirwan           #+#    #+#             */
/*   Updated: 2025/04/22 14:33:04 by skirwan          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "pipex.h"
#include <stdio.h>

t_allocations	*create_start_hd(int argc, char **argv, char **envp)
{
	t_allocations	*allocations;

	allocations = malloc(sizeof(*allocations));
	if (!(allocations))
	{
		write(2, "Error: Insufficient memory", 26);
		exit(EXIT_FAILURE);
	}
	allocations->inputs = take_inputs_hd(argc, argv, envp);
	if (allocations->inputs == NULL)
		(free(allocations), exit(EXIT_FAILURE));
	allocations->list = malloc(sizeof(allocations->list));
	*(allocations->list) = create_list_hd(allocations);
	allocations->pipe_array = create_pipes_hd(allocations);
	return (allocations);
}

t_inputs	*take_inputs_hd(int argc, char **argv, char **envp)
{
	t_inputs	*inputs;

	inputs = malloc(sizeof(*inputs));
	if (!(inputs))
	{
		write(2, "Error: Insufficient memory", 26);
		return (NULL);
	}
	inputs->argc = argc;
	inputs->argv = argv;
	inputs->envp = envp;
	return (inputs);
}

t_list	*create_list_hd(t_allocations *allocations)
{
	char	**split_arg;
	int		i;

	i = 3;
	*(allocations->list) = NULL;
	while (i < (allocations->inputs->argc - 1))
	{
		split_arg = ft_split(allocations->inputs->argv[i], ' ');
		ft_lstadd_back(allocations->list, ft_lstnew(split_arg));
		i++;
	}
	return (find_exe(allocations, find_paths(allocations->inputs->envp)));
}

int	**create_pipes_hd(t_allocations *allocations)
{
	int	pipe_cnt;
	int	free_up;
	int	**pipe_array;

	pipe_array = malloc(((allocations->inputs->argc - 5) + 1) * sizeof(int *));
	if (!(pipe_array))
		exit_conditionally(-2, allocations);
	pipe_cnt = -1;
	while (++pipe_cnt < (allocations->inputs->argc - 5))
	{
		pipe_array[pipe_cnt] = malloc(2 * sizeof(int));
		if (!(pipe_array[pipe_cnt]))
		{
			free_up = -1;
			while (++free_up < pipe_cnt)
				free(pipe_array[free_up]);
			free(pipe_array);
		}
		if (pipe(pipe_array[pipe_cnt]) == -1)
			exit_conditionally(-1, allocations);
	}
	pipe_array[pipe_cnt] = NULL;
	return (pipe_array);
}
