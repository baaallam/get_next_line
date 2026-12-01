/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line_bonus.c                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: kbaaalla <kbaaalla@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/20 18:34:27 by kbaaalla          #+#    #+#             */
/*   Updated: 2026/12/01 19:32:31 by kbaaalla         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "get_next_line_bonus.h"

int	line_len(t_list *list)
{
	int		i;
	char	*content;
	int		len;

	len = 0;
	while (list)
	{
		content = list->content;
		i = 0;
		while (content && content[i])
		{
			len++;
			if (content[i++] == '\n')
				return (len);
		}
		list = list->next;
	}
	return (len);
}

int	has_newline(t_list *list)
{
	int		i;
	char	*c;

	while (list != NULL)
	{
		c = list->content;
		i = 0;
		while (c[i] != '\0')
		{
			if (c[i] == '\n')
				return (1);
			else
				i++;
		}
		list = list->next;
	}
	return (0);
}

void	ft_lstadd_back(t_list **lst, t_list *new)
{
	t_list	*current;

	if (!lst || !new)
		return ;
	if (*lst == NULL)
	{
		*lst = new;
		return ;
	}
	current = *lst;
	while (current->next != NULL)
		current = current->next;
	current->next = new;
}

int	read_to_list(int fd, t_list **str, size_t buffer_size)
{
	ssize_t	r;
	t_list	*string;

	while (!has_newline(*str))
	{
		string = malloc(sizeof(t_list));
		if (!string)
			return (0);
		string->content = malloc(sizeof(char) * (buffer_size + 1));
		if (!string->content)
			return (free(string), 0);
		r = read(fd, string->content, buffer_size);
		if (r <= 0)
		{
			free(string->content);
			free(string);
			if (r == -1)
				return (0);
			break ;
		}
		string->content[r] = '\0';
		string->next = NULL;
		ft_lstadd_back(str, string);
	}
	return (1);
}

char	*get_next_line(int fd)
{
	static t_list	*str[MAX_FD];
	char			*line;
	size_t			buffer_size;

	if (fd < 0 || BUFFER_SIZE <= 0 || fd >= MAX_FD)
		return (NULL);
	buffer_size = (size_t)BUFFER_SIZE;
	if (!read_to_list(fd, &str[fd], buffer_size))
		return (free_list(&str[fd]), NULL);
	if (!str[fd])
		return (NULL);
	line = make_line(str[fd]);
	if (!line)
		return (free_list(&str[fd]), NULL);
	if (!clean_list(&str[fd]))
		return (free(line), NULL);
	return (line);
}
