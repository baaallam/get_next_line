/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line_utils_bonus.c                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: kbaaalla <kbaaalla@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/20 18:34:39 by kbaaalla          #+#    #+#             */
/*   Updated: 2026/12/01 03:21:19 by kbaaalla         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "get_next_line_bonus.h"

void	free_list_bonus(t_bonus **str)
{
	t_bonus	*save;
	t_bonus	*temp;

	save = *str;
	while (save)
	{
		temp = save->next;
		free(save->content);
		free(save);
		save = temp;
	}
	*str = NULL;
}

char	*make_line_bonus(t_bonus *str)
{
	char	*list;
	int		cw;
	int		cr;

	list = malloc(sizeof(char) * (line_len(str) + 1));
	if (!list)
		return (NULL);
	cw = 0;
	while (str != NULL)
	{
		cr = 0;
		while (str->content[cr] != '\n' && str->content[cr] != '\0')
		{
			list[cw] = str->content[cr];
			cw++;
			cr++;
		}
		if (str->content[cr] == '\n')
		{
			list[cw++] = '\n';
			break ;
		}
		str = str->next;
	}
	return (list[cw] = '\0', list);
}

int	clean_list_bonus(t_bonus **str)
{
	// 	t_bonus	*current;
	// 	if (!current)
	// 		return (0);
	// 	current = *str;
	// 	while (current->next != NULL)
	// 		current = current->next;
	return (1);
}
