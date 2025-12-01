/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   utils2.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: aamaya-g <aamaya-g@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/18 15:34:43 by aamaya-g          #+#    #+#             */
/*   Updated: 2025/09/10 18:57:01 by aamaya-g         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../include/minishell.h"

static void	clear_tokenlist(t_token **token_lst)
{
	t_token	*current;
	t_token	*next;

	if (!token_lst || !*token_lst)
		return ;
	current = *token_lst;
	while (current)
	{
		next = current->next;
		if (current->content)
			free(current->content);
		free(current);
		current = next;
	}
	*token_lst = NULL;
}

void	free_env_list(t_env **start)
{
	t_env	*node;
	t_env	*next_node;

	if (!start)
		return ;
	node = *start;
	while (node)
	{
		next_node = node->next;
		my_free((void **)&(node->name));
		my_free((void **)&(node->value));
		my_free((void **)&node);
		node = next_node;
	}
	*start = NULL;
}

void	free_input(t_shell **mini_sh)
{
	if (!(*mini_sh)->input)
		return ;
	if ((*mini_sh)->input->readline)
		my_free((void **)&((*mini_sh)->input->readline));
	if ((*mini_sh)->input->token_lst)
		clear_tokenlist(&(*mini_sh)->input->token_lst);
	if ((*mini_sh)->input->pid)
		my_free((void **)&((*mini_sh)->input->pid));
	my_free((void **)&((*mini_sh)->input));
}

void	free_token_list(t_token *list)
{
	t_token	*current;
	t_token	*next;

	current = list;
	while (current)
	{
		next = current->next;
		if (current->content)
			free(current->content);
		free(current);
		current = next;
	}
}

void	free_shell(t_shell *shell, t_token *external_token)
{
	if (external_token && shell && shell->input && shell->input->token_lst)
	{
		if (external_token != shell->input->token_lst)
			free_token_list(external_token);
	}
	else if (external_token && !shell)
		free_token_list(external_token);
	if (!shell)
		return ;
	if (shell->input)
	{
		clear_tokenlist(&shell->input->token_lst);
		free_input(&shell);
	}
	if (shell->env)
		free_env_list(&(shell->env));
	if (shell->cmd)
		my_free((void **)&(shell->cmd));
	my_free((void **)&shell);
}
