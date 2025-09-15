/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   here_doc_initialisation.c                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: skirwan <skirwan@student.42london.com>     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/22 11:17:46 by skirwan           #+#    #+#             */
/*   Updated: 2025/04/22 13:32:48 by skirwan          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "pipex.h"

void	read_hd(char *limiter, int temp_file)
{
	char	*str;

	ft_printf("pipe heredoc> ");
	str = get_next_line(0);
	while (ft_strncmp(str, limiter, ft_strlen(limiter)) != 0)
	{
		write(temp_file, str, ft_strlen(str));
		free(str);
		ft_printf("pipe heredoc> ");
		str = get_next_line(0);
	}
	free(str);
}
