/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   minishell.h                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: aamaya-g <aamaya-g@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/23 15:12:29 by aamaya-g          #+#    #+#             */
/*   Updated: 2025/09/19 12:23:53 by aamaya-g         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef MINISHELL_H
# define MINISHELL_H

# include "../libft/include/libft.h"
# include <sys/ioctl.h>
# include <signal.h>
# include <limits.h>
# include <readline/readline.h>
# include <readline/history.h>
# include <stdbool.h>
# include <sys/wait.h>
# include <sys/stat.h>
# include <stdlib.h>
# include <stdio.h>
# include <unistd.h>

# define READ_END 0
# define WRITE_END 1
# define STATUS_OK 0
# define STATUS_ERROR -1
# define STATUS_PIPE -2
# define STATUS_EXIT -3
# define GREEN   "\001\033[0;32m\002"
# define BLUE    "\001\033[0;34m\002"
# define RESET   "\001\033[0m\002"

extern int	g_signals;

typedef enum e_bultin
{
	NO_BI,
	BI_ECHO,
	BI_PWD,
	BI_CD,
	BI_EXPORT,
	BI_UNSET,
	BI_ENV,
	BI_EXIT
}	t_builtin;

typedef enum e_type
{
	WORD,
	COMMAND,
	CMD_ARG,
	OP_PIPE,
	REDIR_IN,
	REDIR_OUT,
	REDIR_HD,
	REDIR_APP,
	FILE_PATH,
	LIMITER,
	D_QUOTES,
	S_QUOTES
}	t_type;

typedef struct s_is_command
{
	char	*path_env;
	char	**split_path;
	char	*temp_path;
	char	*full_command;
	int		i;
}	t_is_command;

typedef struct s_token
{
	char			*content;
	t_type			type;
	int				type_numered;
	int				index;
	bool			had_quotes;
	bool			is_single_quoted;
	struct s_token	*next;
}	t_token;

typedef struct s_cmd
{
	int			in_fd;
	int			out_fd;
	int			close_fd;
	int			cmd_argc;
	char		*quotes_conten;
	char		*cmd_path;
	char		**cmd_argv;
	char		**env;
	t_builtin	is_bi;
}	t_cmd;

typedef struct s_env
{
	char			*name;
	char			*value;
	struct s_env	*next;
}	t_env;

typedef struct s_input
{
	t_token	*token_lst;
	char	*readline;
	int		hd_count;
	int		hd_used;
	pid_t	*pid;
	int		*pipes;
	int		pipe_count;
}	t_input;

typedef struct s_shell
{
	t_is_command	*command;
	t_token			*node;
	t_input			*input;
	t_env			*env;
	t_cmd			*cmd;
	int				status;
	int				exit_code;
	char			**envv;
	char			**argumentos;
	char			**st;
	char			**path;
	int				count;
	int				save_stdin;
	int				save_stdout;
}	t_shell;

// BI_CD ===============================================================
void	handle_cd_error(char *path);
int		change_update_dir(t_shell *mini_sh, char *path);
int		bi_cd(t_shell *mini_sh, t_cmd *cmd);
char	*get_cd_env_path(t_shell *mini_sh, const char *var, const char *err);

// BI_CD2 ===============================================================
char	*new_env(t_env **env_list, char *name);
int		update_dir_env(t_shell *mini_sh, char *old_cwd);

// BI_ECHO ===============================================================
bool	is_n(char *arg);
int		bi_echo(t_shell *mini_sh, t_cmd *cmd);

// BI_EXIT ===============================================================
int		bi_exit(t_shell *mini_sh, t_cmd *cmd);
// BI_EXPORT ===============================================================
void	print_export(t_env **start);
int		bi_export(t_shell *mini_sh, t_cmd *cmd);

// BI_PWD ===============================================================
int		bi_pwd(t_shell *mini_sh, t_cmd *cmd);

// BI_UNSET ===============================================================
void	remove_node(t_env **start, char *name);
int		bi_unset(t_shell *mini_sh, t_cmd *cmd);

// BUILTING ===============================================================
int		is_builtin(t_token *node);
int		exec_builtin(t_shell *mini_sh, t_cmd *cmd, t_builtin bi_cmd);
void	exec_one_bi(t_shell *mini_sh, t_token *node, t_builtin bi_cmd);

// CMD_EXIT ===============================================================
void	clear_cmd(t_cmd *cmd);
void	my_free(void **mem);
void	my_close(int *fd);

// ENV ===============================================================
void	addback_envnode(t_env **start, t_env *node);
char	*my_getenv(t_env *start, char *name);
int		is_valid_var_name(const char *argv);
int		print_env(t_env *start);

// EXECUTION_UTILS ========================================================
int		count_args(t_token *node);
int		env_lstsize(t_env *env);
t_cmd	*prepare_cmd_from_tokens(t_shell *shell, t_token *token, int pip_count);

// EXECUTION ===============================================================
char	**argv_node_print(t_token *node);
char	**env_to_array(t_env *env);
void	execution_dispatcher(t_shell *shell, t_token *tokens, int pipe_count);

// EXECUTION2 ===============================================================
void	free_cmd_resources(t_cmd *cmd, t_shell *mini_sh, int error_code);
void	handle_cmd_not_found(t_cmd *cmd, t_shell *mini_sh);
void	exec_child_process(t_cmd *cmd);
void	setup_cmd_struct(t_shell *mini_sh, t_token *node, t_cmd *cmd);
void	execute_single_external_command(t_shell *mini_sh, t_token *node);

// EXPANSION ===============================================================
char	*get_var_value(char *name, t_shell *shell);
char	*extract_var_name(char *str);
char	*expand_variables(char *str, t_shell *shell);
char	*handle_dollar(char *str, int *i, char *final_str, t_shell *shell);
void	perform_expansion(t_token *token_list, t_shell *shell);

// INIT ===============================================================
void	init_cmd(t_cmd *cmd);
void	init_shell(t_shell *shell, t_token *token, char **env);

// IS_COMAND ===============================================================
int		is_command(char *word);
char	*comand_path(char *word, t_env *env_list);

// LEXER_UTILS ===============================================================
t_type	get_previous_token_type(t_token *token_list);
int		handle_output_redirections(t_token *token, char *av);
int		handle_input_redirections(t_token *token, char *av);
int		lexer_redirections(t_token *token, char *av);
int		handle_pipe_and_limiter(t_token *token, char *av, t_token *token_list);

// LEXER ===============================================================
int		lexer_vocal(t_token *token, t_cmd *cmd, char *av, t_token *token_list);
void	add_token_back(t_token **head, t_token *nw);
char	**initialize_lexer(const char *input, t_shell *shell,
			t_token	**token_list_head);
int		process_tokens(char **words, t_token **token_list_head, t_shell *shell);
int		lexer(const char *input, t_shell *shell);

// MAIN / MAIN_LOOP ==========================================================
void	init_shell_data(t_shell **shell);
void	shell_loop(t_shell *shell, t_token *token);

// PIPEX_UTILS ===============================================================
int		create_pipes(int *pipes, int countpipex);
void	close_pipes(int *pipes, int countpipex);
void	exec_pipe(t_shell *shell, t_token *tokens, int pipe_count);

// PIPEX ===============================================================
int		pipex(t_cmd *cmds, char **env, int count);
void	free_cmds(t_cmd *cmds, int pipe_count);

// PROCESS_INPUT ===============================================================
int		create_heredoc_file(const char *limiter);
int		update_heredoc_token(t_token *redir_node);
int		handle_heredoc(t_token *redir_node);

// PROCESS_INPUT2 =============================================================
int		preprocess_heredocs(t_token *token_list);
int		validate_and_preprocess_tokens(t_shell *shell);
void	execute_tokens(t_shell *shell);
int		process_input_line(t_shell *shell, char *line);

// QUOTES =============================================================
char	*initialize_result(char *str, int *len, int *i, int *j);
void	process_quotes(char *str, char *result, int *i, int *j);
char	*remove_quotes(char *str);
int		qoutes_total(char **av, int index, t_token *token);
int		quotes(char *str, t_cmd *cmd, t_token *token, char **av);

// REDIRECTIONS ===============================================================
int		handle_redirections(t_shell *mini_sh, t_token *node, t_cmd *cmd);
void	open_here_doc_file(t_shell *mini_sh, int *in_fd);
void	open_infile(t_token *node, int *in_fd);
void	open_outfile(t_token *node, int *out_fd);

// SIGNALS ===============================================================
void	setup_interactive_signals(void);

// SYNTAX_VALIDATOR ==========================================================
int		validate_token_sequence(t_token *tokens);

// TYPE ===============================================================
int		is_file(char *route);
int		is_directory(char *route);

// UTILS ==============================================================
void	free_split(char **array);
void	my_perr(const char *msg, bool should_exit, int exit_code);
void	free_token(t_token *token);

// UTILS2 ===============================================================
void	free_token_list(t_token *list);
void	free_env_list(t_env **start);
void	free_shell(t_shell *shell, t_token *token);

// VAR_FT ===============================================================
void	add_var(t_shell *ini_sh, char *name, char *value);
t_env	*copy_env(char **env);
void	register_var(t_shell *mini_sh, const char *argv);

#endif
