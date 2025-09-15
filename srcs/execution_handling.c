/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   execution_handling.c                               :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: skirwan <skirwan@student.42london.com>     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/08 13:01:58 by skirwan           #+#    #+#             */
/*   Updated: 2025/04/22 14:55:28 by skirwan          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "pipex.h"
#include <unistd.h>

void	loop_cmds(t_allocations *allocations)
{
	pid_t		*cpid;
	int			status;
	int			i;

	cpid = malloc((ft_lstsize(*(allocations->list))) * sizeof(*cpid));
	dup2(allocations->inputs->infilefd, STDIN_FILENO);
	close(allocations->inputs->infilefd);
	fork_and_exe(allocations, cpid);
	close(STDIN_FILENO);
	i = 0;
	while (i < (ft_lstsize(*(allocations->list))))
	{
		waitpid(cpid[i], &status, 0);
		i++;
	}
	free(cpid);
	exit_conditionally(WEXITSTATUS(status), allocations);
}

void	fork_and_exe(t_allocations *allocations, pid_t *cpid)
{
	t_list	*cmd;
	int		i;

	cmd = *(allocations->list);
	i = 0;
	while (cmd != NULL)
	{
		cpid[i] = fork();
		if (cpid[i] == 0)
			child_p(i, cmd, allocations, cpid);
		if (cmd->next != NULL)
		{
			close(allocations->pipe_array[i][1]);
			dup2(allocations->pipe_array[i][0], STDIN_FILENO);
			close(allocations->pipe_array[i][0]);
		}
		i++;
		cmd = cmd->next;
	}
}

void	child_p(int i, t_list *ptr, t_allocations *allocations, pid_t *cpid)
{
	if (ptr->next != NULL)
	{
		close(allocations->pipe_array[i][0]);
		dup2(allocations->pipe_array[i][1], STDOUT_FILENO);
	}
	else
		last_cmd_fh(allocations, cpid);
	if (((char **)ptr->content)[0] == NULL)
	{
		close_pipes(allocations, i);
		(free(cpid), exit_conditionally(127, allocations));
	}
	if (execve(((char **)ptr->content)[0],
		ptr->content, allocations->inputs->envp) < 0)
	{
		close_pipes(allocations, i);
		(free(cpid), exit_conditionally(-3, allocations));
	}
}

void	last_cmd_fh(t_allocations *allocations, pid_t *cpid)
{
	if (ft_strncmp("here_doc", allocations->inputs->argv[1], 9) == 0)
	{
		allocations->inputs->outfilefd = open
			(allocations->inputs->argv[allocations->inputs->argc - 1],
				O_WRONLY | O_CREAT | O_APPEND, 0666);
	}
	else
	{
		allocations->inputs->outfilefd = open
			(allocations->inputs->argv[allocations->inputs->argc - 1],
				O_WRONLY | O_CREAT | O_TRUNC, 0666);
	}
	if (allocations->inputs->outfilefd == -1)
		(free(cpid), exit_conditionally(-4, allocations));
	dup2(allocations->inputs->outfilefd, STDOUT_FILENO);
	close(allocations->inputs->outfilefd);
}

void	close_pipes(t_allocations *allocations, int i)
{
	if (allocations->pipe_array[i])
	{
		close(allocations->pipe_array[i][1]);
		i++;
	}
	while (allocations->pipe_array[i])
	{
		close(allocations->pipe_array[i][0]);
		close(allocations->pipe_array[i][1]);
		i++;
	}
}
