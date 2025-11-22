/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: user <user@student.42.fr>                  +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/01/01 00:00:00 by user              #+#    #+#             */
/*   Updated: 2024/01/01 00:00:00 by user             ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "get_next_line.h"

static char	*append_to_backup(char *backup, char *buffer)
{
	char	*temp;

	if (!backup)
		backup = ft_strdup("");
	temp = backup;
	backup = ft_strjoin(temp, buffer);
	free(temp);
	return (backup);
}

static char	*read_line(int fd, char *buffer, char *backup)
{
	int		read_bytes;

	read_bytes = 1;
	while (read_bytes != 0)
	{
		read_bytes = read(fd, buffer, BUFFER_SIZE);
		if (read_bytes == -1)
		{
			if (backup)
				free(backup);
			return (NULL);
		}
		buffer[read_bytes] = '\0';
		backup = append_to_backup(backup, buffer);
		if (!backup)
			return (NULL);
		if (ft_strchr(backup, '\n'))
			break ;
	}
	return (backup);
}

static char	*extract_line(char *line)
{
	int		i;
	char	*result;

	i = 0;
	while (line[i] && line[i] != '\n')
		i++;
	if (line[i] == '\n')
		i++;
	result = ft_substr(line, 0, i);
	return (result);
}

static char	*get_remainder(char *line)
{
	int		i;
	char	*result;

	i = 0;
	while (line[i] && line[i] != '\n')
		i++;
	if (line[i] == '\n')
		i++;
	if (!line[i])
	{
		free(line);
		return (NULL);
	}
	result = ft_strdup(line + i);
	free(line);
	return (result);
}

char	*get_next_line(int fd)
{
	static char	*backup;
	char		*buffer;
	char		*line;

	if (fd < 0 || BUFFER_SIZE <= 0)
		return (NULL);
	buffer = (char *)malloc(sizeof(char) * (BUFFER_SIZE + 1));
	if (!buffer)
		return (NULL);
	line = read_line(fd, buffer, backup);
	free(buffer);
	if (!line || !line[0])
	{
		if (line)
			free(line);
		backup = NULL;
		return (NULL);
	}
	buffer = extract_line(line);
	backup = get_remainder(line);
	return (buffer);
}
