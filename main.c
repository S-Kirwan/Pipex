/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: skirwan <skirwan@student.42london.com>     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/03/19 12:13:56 by skirwan           #+#    #+#             */
/*   Updated: 2025/04/22 13:58:51 by skirwan          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "pipex.h"

int	main(int argc, char **argv, char **envp)
{
	t_allocations	*allocations;
	int				pipe1[2];

	if (argc < 4)
		exit(1);
	if (ft_strncmp(argv[1], "here_doc", 9) == 0)
	{
		if (pipe(pipe1) == -1)
			(perror(NULL), exit(EXIT_FAILURE));
		read_hd(argv[2], pipe1[1]);
		if (close(pipe1[1]) < 0)
			(perror(NULL), exit(EXIT_FAILURE));
		allocations = create_start_hd(argc, argv, envp);
		allocations->inputs->infilefd = pipe1[0];
	}
	else
		allocations = create_start(argc, argv, envp);
	loop_cmds(allocations);
	exit(1);
	return (0);
}
