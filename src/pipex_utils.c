/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   pipex_utils.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: aamaya-g <aamaya-g@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/15 13:10:29 by aamaya-g          #+#    #+#             */
/*   Updated: 2025/09/18 18:52:34 by aamaya-g         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../include/minishell.h"

int	create_pipes(int *pipes, int countpipex)
{
	int	n;

	n = 0;
	while (n < countpipex)
	{
		if (pipe(&pipes[n * 2]) == -1)
		{
			perror("pipe failed");
			return (1);
		}
		n++;
	}
	return (0);
}

void	close_pipes(int *pipes, int countpipex)
{
	int	j;

	j = 0;
	while (j < countpipex)
	{
		close(pipes[j * 2]);
		close(pipes[j * 2 + 1]);
		j++;
	}
}

void	exec_pipe(t_shell *shell, t_token *tokens, int pipe_count)
{
	t_cmd	*cmds;
	char	**env;

	cmds = prepare_cmd_from_tokens(shell, tokens, pipe_count);
	if (!cmds)
		return ;
	env = env_to_array(shell->env);
	pipex(cmds, env, pipe_count);
	free_cmds(cmds, pipe_count);
	free_split(env);
}
