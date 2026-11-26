/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line_utils_bonus.c                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: dmeyer <dmeyer@student.42madrid.com>       +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/10/30 17:50:06 by dmeyer            #+#    #+#             */
/*   Updated: 2026/11/18 21:09:52 by dmeyer           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "get_next_line_bonus.h"

int	ft_add_node(t_list **lst, char *content)
{
	t_list	*node;
	t_list	*last;

	if (!content)
		return (0);
	node = malloc(sizeof(t_list));
	if (!node)
	{
		free(content);
		return (0);
	}
	node->content = content;
	node->next = NULL;
	if (!*lst)
	{
		*lst = node;
		return (1);
	}
	last = *lst;
	while (last->next)
		last = last->next;
	last->next = node;
	return (1);
}

void	ft_lstclear(t_list **lst, void (*del)(void *))
{
	t_list	*next;

	if (!lst || !del)
		return ;
	while (*lst)
	{
		next = (*lst)->next;
		del((*lst)->content);
		free(*lst);
		*lst = next;
	}
}

char	*ft_lstpop(t_list **lst)
{
	t_list	*node;
	char	*content;

	if (!lst || !*lst)
		return (NULL);
	node = *lst;
	content = node->content;
	*lst = node->next;
	free(node);
	return (content);
}

char	*ft_strjoin(const char *s1, const char *s2)
{
	char	*joined;
	int		i;
	int		j;

	i = 0;
	if (!s1)
		s1 = "";
	joined = malloc(length_senten(s1, '\0') + length_senten(s2, '\0') + 1);
	if (!joined)
		return (NULL);
	while (s1[i])
	{
		joined[i] = s1[i];
		i++;
	}
	j = 0;
	while (s2[j])
	{
		joined[i + j] = s2[j];
		j++;
	}
	joined[i + j] = '\0';
	return (joined);
}

int	ft_lst_needs_read(t_list *lst)
{
	int	len;

	if (!lst)
		return (1);
	if (lst->next)
		return (0);
	len = length_senten(lst->content, '\0');
	return (lst->content[len - 1] != '\n');
}
