/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   command_handling.c                                 :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: skirwan <skirwan@student.42london.com>     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/08 12:46:45 by skirwan           #+#    #+#             */
/*   Updated: 2025/04/11 18:37:23 by skirwan          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "pipex.h"

char	**find_paths(char **envp)
{
	char	**paths;
	int		i;

	i = 0;
	while (envp[i])
	{
		if (ft_strnstr(envp[i], "PATH", 4))
		{
			envp[i] += 5;
			paths = ft_split(envp[i], ':');
			return (paths);
		}
		i++;
	}
	return (NULL);
}

char	*create_path(char **paths, t_list *ptr)
{
	char	*str;
	char	*exe;
	int		i;

	i = 0;
	if (!(paths))
	{
		cmd_not_found(((char **)ptr->content)[0]);
		return (NULL);
	}
	while (paths[i])
	{
		str = ft_strjoin(paths[i], "/");
		exe = ft_strjoin(str, ((char **)ptr->content)[0]);
		free(str);
		if (access(exe, X_OK) == 0)
			return (exe);
		free(exe);
		i++;
	}
	cmd_not_found(((char **)ptr->content)[0]);
	return (NULL);
}

t_list	*find_exe(t_allocations *allocations, char **paths)
{
	t_list	*cmd;
	char	*tmp;
	int		i;

	i = -1;
	cmd = *(allocations->list);
	while (cmd != NULL)
	{
		if (access(((char **)cmd->content)[0], F_OK | X_OK) == 0)
		{
			cmd = cmd->next;
			continue ;
		}
		tmp = ((char **)cmd->content)[0];
		((char **)cmd->content)[0] = create_path(paths, cmd);
		free(tmp);
		cmd = cmd->next;
	}
	if (paths)
	{
		while (paths[++i])
			free(paths[i]);
	}
	free (paths);
	return (*allocations->list);
}

void	cmd_not_found(char *exe)
{
	write (2, "zsh: command not found: ", 24);
	write (2, exe, ft_strlen(exe));
	write (2, "\n", 1);
}
