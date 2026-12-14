/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line_bonus.c                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ayteyssi <ayteyssi@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/12/04 10:27:15 by ayteyssi          #+#    #+#             */
/*   Updated: 2026/01/08 17:47:34 by ayteyssi         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "get_next_line_bonus.h"

static char	*gnl_join(char *line, char *buff)
{
	char	*new;

	if (search_line_feed(buff) != -1)
		new = malloc(sizeof(char)
				* (gnl_strlen(line) + search_line_feed(buff) + 2));
	else
		new = malloc(sizeof(char) * (gnl_strlen(line) + gnl_strlen(buff) + 1));
	if (new == NULL)
	{
		free(line);
		return (NULL);
	}
	new[0] = '\0';
	if (line != NULL)
		ft_strncat(new, line, gnl_strlen(line));
	if (search_line_feed(buff) != -1)
		ft_strncat(new, buff, search_line_feed(buff) + 1);
	else
		ft_strncat(new, buff, gnl_strlen(buff));
	free(line);
	return (new);
}

static char	*next_line(int fd, char *buff, char *line)
{
	int	read_value;

	read_value = BUFFER_SIZE;
	while (search_line_feed(line) == -1 && read_value == BUFFER_SIZE)
	{
		read_value = read(fd, buff, BUFFER_SIZE);
		if (read_value == -1)
		{
			free(line);
			return (NULL);
		}
		if (read_value != 0)
		{
			buff[read_value] = '\0';
			line = gnl_join(line, buff);
		}
		if (line == NULL)
			return (NULL);
	}
	return (line);
}

static void	memmove_buff(char *buff)
{
	int	line_feed;
	int	i;

	line_feed = search_line_feed(buff);
	if (line_feed == -1)
	{
		buff[0] = '\0';
		return ;
	}
	line_feed++;
	i = 0;
	while (buff[line_feed + i] != '\0')
	{
		buff[i] = buff[line_feed + i];
		i++;
	}
	buff[i] = '\0';
}

char	*get_next_line(int fd)
{
	static char	buff[1024][BUFFER_SIZE + 1];
	char		*line;

	if (BUFFER_SIZE < 1)
		return (NULL);
	line = NULL;
	if (fd < 0 || gnl_strlen(buff[fd]) != 0)
	{
		if (fd > -1)
			line = gnl_join(line, buff[fd]);
		if (fd < 0 || line == NULL)
		{
			buff[fd][0] = '\0';
			return (NULL);
		}
	}
	line = next_line(fd, buff[fd], line);
	if (line == NULL)
	{
		buff[fd][0] = '\0';
		return (NULL);
	}
	memmove_buff(buff[fd]);
	return (line);
}
