/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   quotes.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: aamaya-g <aamaya-g@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/30 16:35:13 by aamaya-g          #+#    #+#             */
/*   Updated: 2025/09/18 19:33:07 by aamaya-g         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../include/minishell.h"

char	*initialize_result(char *str, int *len, int *i, int *j)
{
	char	*result;

	*len = ft_strlen(str);
	result = malloc(*len + 1);
	if (!result)
		return (NULL);
	*i = 0;
	*j = 0;
	return (result);
}

void	process_quotes(char *str, char *result, int *i, int *j)
{
	char	quote_char;
	bool	in_quotes;

	quote_char = 0;
	in_quotes = false;
	while (str[*i])
	{
		if (!in_quotes && (str[*i] == '"' || str[*i] == '\''))
		{
			quote_char = str[*i];
			in_quotes = true;
			(*i)++;
		}
		else if (in_quotes && str[*i] == quote_char)
		{
			in_quotes = false;
			quote_char = 0;
			(*i)++;
		}
		else
			result[(*j)++] = str[(*i)++];
	}
}

char	*remove_quotes(char *str)
{
	int		len;
	int		i;
	int		j;
	char	*result;

	if (!str)
		return (NULL);
	result = initialize_result(str, &len, &i, &j);
	if (!result)
		return (NULL);
	process_quotes(str, result, &i, &j);
	result[j] = '\0';
	return (result);
}

int	qoutes_total(char **av, int index, t_token *token)
{
	while (av[index + 1] != NULL)
	{
		if (ft_strchr(av[index + 1], '"') != NULL)
		{
			token->had_quotes = false;
			break ;
		}
		index++;
	}
	if (token->had_quotes == true)
		return (1);
	return (0);
}

int	quotes(char *str, t_cmd *cmd, t_token *token, char **av)
{
	int	index;

	(void)cmd;
	(void)str;
	index = token->index;
	token->type = D_QUOTES;
	token->had_quotes = true;
	return (qoutes_total(av, index, token));
}
