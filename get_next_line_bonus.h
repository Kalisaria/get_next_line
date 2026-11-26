/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line_bonus.h                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: dmeyer <dmeyer@student.42madrid.com>       +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/06 16:07:57 by dmeyer            #+#    #+#             */
/*   Updated: 2026/11/18 21:34:28 by dmeyer           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef GET_NEXT_LINE_BONUS_H
# define GET_NEXT_LINE_BONUS_H

# include <stdlib.h>
# include <unistd.h>

# ifndef BUFFER_SIZE
#  define BUFFER_SIZE 42
# endif

# define FD_MAX 4096

typedef struct s_list
{
	char			*content;
	struct s_list	*next;
}					t_list;

char	*get_next_line(int fd);
int		length_senten(const char *s, char c);
char	*ft_worddup(char *s, int len);
int		ft_split(char *s, t_list **lst);
int		ft_read_to_list(int fd, t_list **lst);
int		ft_add_node(t_list **lst, char *content);
void	ft_lstclear(t_list **lst, void (*del)(void *));
char	*ft_lstpop(t_list **lst);
char	*ft_strjoin(const char *s1, const char *s2);
int		ft_lst_needs_read(t_list *lst);

#endif
