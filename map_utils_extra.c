/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   map_utils_extra.c                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: dibsejra <dibsejra@student.42lausanne.c    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/03/22 15:50:10 by dibsejra          #+#    #+#             */
/*   Updated: 2025/03/22 16:13:52 by dibsejra         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "so_long.h"

/*
* Compte le nombre de lignes dans un fichier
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
* Vérifie la position du joueur dans une ligne de la carte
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
* Trouve la position de départ du joueur sur la carte
*/
void	find_start(char **map, t_map *node)
{
	int		i;
	t_pos	*start;

	start = malloc(sizeof(t_pos));
	if (!start)
	{
		ft_printf("Error\nÉchec d'allocation mémoire\n");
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
