/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   map_utils_extra.c                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: dibsejra <dibsejra@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/03/22 15:50:10 by dibsejra          #+#    #+#             */
/*   Updated: 2025/03/25 17:26:19 by dibsejra         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "so_long.h"

/*
* Counts the number of lines in a file
*/
int	count_lines(int *fd, char *map_path)
{
	int		count;
	char	buf[BUFFER_SIZE];
	ssize_t	bytes_read;
	int		i;

	count = 0;
	bytes_read = read(*fd, buf, BUFFER_SIZE);
	if (bytes_read <= 0)
		return (-2);
	while (bytes_read > 0)
	{
		i = 0;
		while (i < bytes_read)
		{
			if (buf[i] == '\n')
				count++;
			i++;
		}
		bytes_read = read(*fd, buf, BUFFER_SIZE);
	}
	close(*fd);
	*fd = open(map_path, O_RDONLY);
	return (count);
}

/*
* Checks the player's position in a line of the map
*/
static void	check_player_in_line(char *line, int y, t_pos *start)
{
	int	x;

	x = 0;
	while (line[x])
	{
		if (line[x] == 'P')
		{
			start->y = y;
			start->x = x;
		}
		x++;
	}
}

/*
* Finds the player's starting position on the map
*/
void	find_start(char **map, t_map *node)
{
	int		i;
	t_pos	*start;

	start = malloc(sizeof(t_pos));
	if (!start)
	{
		ft_printf("Error\nMemory allocation failed\n");
		free_elements(node);
	}
	i = 0;
	while (map[i])
	{
		check_player_in_line(map[i], i, start);
		i++;
	}
	node->start = start;
}
