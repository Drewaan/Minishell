/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   pipex.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: aamaya-g <aamaya-g@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/18 17:21:44 by aamaya-g          #+#    #+#             */
/*   Updated: 2025/09/18 14:27:33 by aamaya-g         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../include/minishell.h"

static void	setup_child_fds(t_input *px, int i, t_cmd *cmds)
{
	if (cmds[i].in_fd != STDIN_FILENO)
		dup2(cmds[i].in_fd, STDIN_FILENO);
	else if (i != 0)
		dup2(px->pipes[(i - 1) * 2], STDIN_FILENO);
	if (cmds[i].out_fd != STDOUT_FILENO)
		dup2(cmds[i].out_fd, STDOUT_FILENO);
	else if (i != px->pipe_count)
		dup2(px->pipes[i * 2 + 1], STDOUT_FILENO);
}

static void	child_process(t_input *px, int i, char **env, t_cmd *cmds)
{
	if (!cmds[i].cmd_path)
	{
		write(2, "minishell: ", 11);
		if (cmds[i].cmd_argv && cmds[i].cmd_argv[0])
			write(2, cmds[i].cmd_argv[0], strlen(cmds[i].cmd_argv[0]));
		write(2, ": command not found\n", 20);
		exit(127);
	}
	setup_child_fds(px, i, cmds);
	close_pipes(px->pipes, px->pipe_count);
	execve(cmds[i].cmd_path, cmds[i].cmd_argv, env);
	perror("execve failed");
	exit(127);
}

static int	launch_pipe_processes(t_input *px, char **env, t_cmd *cmds)
{
	int	i;

	i = 0;
	while (i <= px->pipe_count)
	{
		px->pid[i] = fork();
		if (px->pid[i] == -1)
			return (perror("fork"), 1);
		if (px->pid[i] == 0)
			child_process(px, i, env, cmds);
		i++;
	}
	return (0);
}

void	free_cmds(t_cmd *cmds, int pipe_count)
{
	int	i;

	if (!cmds)
		return ;
	i = 0;
	while (i <= pipe_count)
	{
		if (cmds[i].cmd_argv)
			free_split(cmds[i].cmd_argv);
		if (cmds[i].cmd_path)
			free(cmds[i].cmd_path);
		i++;
	}
	free(cmds);
}

int	pipex(t_cmd *cmds, char **env, int count)
{
	t_input	px;
	int		i;

	px.pipe_count = count;
	px.pipes = malloc(sizeof(int) * 2 * count);
	if (!px.pipes)
		return (perror("malloc"), 1);
	if (create_pipes(px.pipes, count) != 0)
		return (free(px.pipes), 1);
	px.pid = malloc(sizeof(pid_t) * (count + 1));
	if (!px.pid)
		return (free(px.pipes), perror("malloc"), 1);
	if (launch_pipe_processes(&px, env, cmds) != 0)
		return (free(px.pipes), free(px.pid), 1);
	close_pipes(px.pipes, px.pipe_count);
	i = 0;
	while (i <= px.pipe_count)
		waitpid(px.pid[i++], NULL, 0);
	free(px.pipes);
	free(px.pid);
	return (0);
}
