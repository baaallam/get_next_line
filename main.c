/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: kbaaalla <kbaaalla@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/20 18:34:43 by kbaaalla          #+#    #+#             */
/*   Updated: 2026/12/01 00:54:08 by kbaaalla         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

// #include "get_next_line.c"

// void	free_list(t_list **str)
// {
// 	t_list	*save;
// 	t_list	*temp;

// 	save = *str;
// 	while (save)
// 	{
// 		temp = save->next;
// 		free(save->content);
// 		free(save);
// 		save = temp;
// 	}
// 	*str = NULL;
// }

// #include <stdio.h>
// #include <string.h>

// int	main(void)
// {
// 	t_list *node1;
// 	t_list *node2;
// 	t_list *node3;
// 	t_list *save;
// 	char *str;
// 	char *str1;
// 	char *str2;

// 	str = strdup("hello");
// 	str1 = strdup("fatima");
// 	str2 = strdup("ahmed");

// 	node1 = malloc(sizeof(t_list) * 5);
// 	if (!node1)
// 		return (0);
// 	node2 = malloc(sizeof(t_list) * 5);
// 	if (!node2)
// 		return (0);
// 	node3 = malloc(sizeof(t_list) * 5);
// 	if (!node3)
// 		return (0);

// 	save = node1;
// 	node1->content = str;
// 	node2->content = str1;
// 	node3->content = str2;
// 	node3->next = NULL;

// 	node1->next = node2;
// 	node2->next = node3;

// 	while (node1->next != NULL)
// 	{
// 		printf("%s\n", node1->content);
// 		node1 = node1->next;
// 	}
// 	printf("%s\n", node1->content);
// 	free_list(&save);
// }