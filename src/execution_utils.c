/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   execution_utils.c                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: aamaya-g <aamaya-g@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/22 21:08:25 by aamaya-g          #+#    #+#             */
/*   Updated: 2025/09/18 18:47:39 by aamaya-g         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../include/minishell.h"

int	count_args(t_token *node)
{
	int	count;

	count = 0;
	while (node && node->type != OP_PIPE)
	{
		if (node->type == COMMAND || node->type == WORD
			|| node->type == CMD_ARG)
			count++;
		else if (node->type == REDIR_IN || node->type == REDIR_OUT
			|| node->type == REDIR_APP || node->type == REDIR_HD)
		{
			if (node->next)
				node = node->next;
		}
		node = node->next;
	}
	return (count);
}

int	env_lstsize(t_env *env)
{
	int	size;

	size = 0;
	while (env)
	{
		size++;
		env = env->next;
	}
	return (size);
}

t_cmd	*prepare_cmd_from_tokens(t_shell *shell, t_token *token, int pip_count)
{
	t_cmd	*cmds;
	t_token	*node;
	int		i;

	cmds = malloc(sizeof(t_cmd) * (pip_count + 1));
	if (!cmds)
		return (NULL);
	node = token;
	i = 0;
	while (i <= pip_count && node)
	{
		init_cmd(&cmds[i]);
		handle_redirections(shell, node, cmds);
		cmds[i].cmd_argv = argv_node_print(node);
		if (cmds[i].cmd_argv && cmds[i].cmd_argv[0])
			cmds[i].cmd_path = comand_path(cmds[i].cmd_argv[0], shell->env);
		while (node && node->type != OP_PIPE)
			node = node->next;
		if (node && node->type == OP_PIPE)
			node = node->next;
		i++;
	}
	return (cmds);
}
