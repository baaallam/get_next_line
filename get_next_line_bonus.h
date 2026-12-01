/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line_bonus.h                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: kbaaalla <kbaaalla@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/20 18:34:35 by kbaaalla          #+#    #+#             */
/*   Updated: 2026/12/01 03:18:09 by kbaaalla         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef GET_NEXT_LINE_BONUS_H
# define GET_NEXT_LINE_BONUS_H

# ifndef BUFFER_SIZE
#  define BUFFER_SIZE 1
# endif

# include <stdlib.h>
# include <unistd.h>

typedef struct s_list
{
	char			*content;
	struct s_list	*next;
}					t_bonus;

char				*get_next_line_bonus(int fd);
int					read_to_list_bonus(int fd, t_bonus **str,
						size_t buffer_size);
int					has_newline_bonus(t_bonus *list);
void				ft_lstadd_back_bonus(t_bonus **lst, t_bonus *new);
t_bonus				*ft_lstlast_bonus(t_bonus *lst);
int					line_len_bonus(t_bonus *list);
void				free_list_bonus(t_bonus **str);
char				*make_line_bonus(t_bonus *str);
int					clean_list_bonus(t_bonus **lst);

#endif