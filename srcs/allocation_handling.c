/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   allocation_handling.c                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: skirwan <skirwan@student.42london.com>     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/11 13:13:11 by skirwan           #+#    #+#             */
/*   Updated: 2025/04/22 13:23:31 by skirwan          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "pipex.h"
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>

t_allocations	*create_start(int argc, char **argv, char **envp)
{
	t_allocations	*allocations;

	allocations = malloc(sizeof(*allocations));
	if (!(allocations))
	{
		write(2, "Error: Insufficient memory", 26);
		exit(EXIT_FAILURE);
	}
	allocations->inputs = take_inputs(argc, argv, envp);
	if (allocations->inputs == NULL)
		(free(allocations), exit(EXIT_FAILURE));
	allocations->list = malloc(sizeof(allocations->list));
	if (allocations->list == NULL)
		(free(allocations->inputs), free(allocations), exit(EXIT_FAILURE));
	*(allocations->list) = create_list(allocations);
	allocations->pipe_array = create_pipes(allocations);
	return (allocations);
}

t_inputs	*take_inputs(int argc, char **argv, char **envp)
{
	t_inputs	*inputs;

	inputs = malloc(sizeof(*inputs));
	if (!(inputs))
	{
		write(2, "Error: Insufficient memory", 26);
		return (NULL);
	}
	inputs->infilefd = open(argv[1], O_RDONLY);
	if (inputs->infilefd == -1)
	{
		perror(argv[1]);
		inputs->infilefd = STDIN_FILENO;
	}
	inputs->argc = argc;
	inputs->argv = argv;
	inputs->envp = envp;
	return (inputs);
}

t_list	*create_list(t_allocations *allocations)
{
	char	**split_arg;
	int		i;

	i = 2;
	*(allocations->list) = NULL;
	while (i < (allocations->inputs->argc - 1))
	{
		if (!*(allocations->inputs->argv[i]))
		{
			split_arg = malloc(1 * sizeof(char *));
			*split_arg = malloc(2 * sizeof(char));
			split_arg[0][0] = ' ';
			split_arg[0][1] = '\0';
			ft_lstadd_back(allocations->list, ft_lstnew(split_arg));
		}
		else
		{
			split_arg = ft_split(allocations->inputs->argv[i], ' ');
			ft_lstadd_back(allocations->list, ft_lstnew(split_arg));
		}
		i++;
	}
	return (find_exe(allocations, find_paths(allocations->inputs->envp)));
}

int	**create_pipes(t_allocations *allocations)
{
	int	pipe_cnt;
	int	free_up;
	int	**pipe_array;

	pipe_array = malloc(((allocations->inputs->argc - 4) + 1) * sizeof(int *));
	if (!(pipe_array))
		exit_conditionally(-2, allocations);
	pipe_cnt = -1;
	while (++pipe_cnt < (allocations->inputs->argc - 4))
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
