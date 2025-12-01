/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: aamaya-g <aamaya-g@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/15 13:45:38 by aamaya-g          #+#    #+#             */
/*   Updated: 2025/09/10 18:56:37 by aamaya-g         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../include/minishell.h"

void	init_shell_data(t_shell **shell)
{
	*shell = ft_calloc(1, sizeof(t_shell));
	if (!*shell)
	{
		ft_putstr_fd("Failed to allocate memory for shell\n", 2);
		exit(1);
	}
	(*shell)->cmd = ft_calloc(1, sizeof(t_cmd));
	(*shell)->input = ft_calloc(1, sizeof(t_input));
	if (!(*shell)->cmd || !(*shell)->input)
	{
		ft_putstr_fd("Failed to allocate memory for cmd/input\n", 2);
		exit(1);
	}
}

int	main(int ac, char **av, char **env)
{
	t_shell	*shell;
	t_token	*token;

	(void)ac;
	(void)av;
	token = ft_calloc(1, sizeof(t_token));
	init_shell_data(&shell);
	setup_interactive_signals();
	init_shell(shell, token, env);
	shell_loop(shell, token);
	free_shell(shell, token);
	return (0);
}
