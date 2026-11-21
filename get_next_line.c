/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: kbaaalla <kbaaalla@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/20 18:34:47 by kbaaalla          #+#    #+#             */
/*   Updated: 2026/11/21 04:32:05 by kbaaalla         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "get_next_line.h"

char	*get_next_line(int fd)
{
	static t_list *stash;
	char *line;

	if (fd < 0 || BUFFER_SIZE <= 0)
		return (NULL);
	if (!read_to_list(fd, &stash))
		return (free_list(&stash), NULL);
	if (!stash)
		return (NULL);
	line = make_line(stash);
	if (!line)
		return (free_list(&stash), NULL);
	if (!clean_list(&stash))
		return (free(line), NULL);

	return (line);
}