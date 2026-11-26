/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line_bonus.c                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: dmeyer <dmeyer@student.42madrid.com>       +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/18 11:45:41 by dmeyer            #+#    #+#             */
/*   Updated: 2026/11/18 21:37:40 by dmeyer           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "get_next_line_bonus.h"

int	length_senten(const char *s, char c)
{
	int	i;

	i = 0;
	while (s[i] && s[i] != c)
		i++;
	return (i);
}

char	*ft_worddup(char *s, int len)
{
	char	*word;
	int		i;

	word = malloc(len + 1);
	if (!word)
		return (NULL);
	i = 0;
	while (i < len)
	{
		word[i] = s[i];
		i++;
	}
	word[i] = '\0';
	return (word);
}

int	ft_split(char *s, t_list **lst)
{
	int	len;

	while (*s)
	{
		len = length_senten(s, '\n');
		if (s[len] == '\n')
			len++;
		if (!ft_add_node(lst, ft_worddup(s, len)))
		{
			ft_lstclear(lst, free);
			return (0);
		}
		s += len;
	}
	return (1);
}

int	ft_read_to_list(int fd, t_list **lst)
{
	char	*buf;
	char	*prev;
	char	*joined;
	int		bytes;

	buf = malloc(BUFFER_SIZE + 1);
	if (!buf)
		return (-1);
	bytes = read(fd, buf, BUFFER_SIZE);
	if (bytes < 0)
	{
		free(buf);
		return (-1);
	}
	buf[bytes] = '\0';
	prev = ft_lstpop(lst);
	joined = ft_strjoin(prev, buf);
	free(prev);
	free(buf);
	if (!joined || !ft_split(joined, lst))
		bytes = -1;
	free(joined);
	return (bytes);
}

char	*get_next_line(int fd)
{
	static t_list	*lst[FD_MAX];
	int				bytes;

	if (fd < 0 || fd >= FD_MAX || BUFFER_SIZE <= 0)
		return (NULL);
	bytes = 1;
	while (bytes > 0 && ft_lst_needs_read(lst[fd]))
		bytes = ft_read_to_list(fd, &lst[fd]);
	if (bytes < 0)
	{
		ft_lstclear(&lst[fd], free);
		return (NULL);
	}
	return (ft_lstpop(&lst[fd]));
}
