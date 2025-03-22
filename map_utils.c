/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   map_utils.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: dibsejra <dibsejra@student.42lausanne.c    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/03/03 00:53:44 by dibsejra          #+#    #+#             */
/*   Updated: 2025/03/22 11:47:44 by dibsejra         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "so_long.h"

void	map_check(t_map *node)
{
	printf("Début de map_check\n");
	init_map(node);
	printf("init_map terminé\n");
	line_len_check(node);
	printf("line_len_check terminé\n");
	char_check(node);
	printf("char check terminé\n");
	check_borders(node, node->height, node->width);
	printf("check_borders terminé\n");
	find_start(node->map, node);
	node->player = node->start;
	bfs(node->visited, node, (*node->start));
	if (node->c_total != node->c_bfs
		|| node->e_total != node->e_bfs)
		free_elements(node);
	node->map[node->exit->y][node->exit->x] = 'E';
}
/*void map_check(t_map *node)
{
    printf("Début de map_check\n");
    init_map(node);
    printf("init_map terminé\n");
    line_len_check(node);
    printf("line_len_check terminé\n");
    char_check(node);
    printf("char check terminé\n");
    check_borders(node, node->height, node->width);
    printf("check_borders terminé\n");
    
    printf("Recherche du point de départ...\n");
    find_start(node->map, node);
    printf("Point de départ trouvé: (%d, %d)\n", node->start->y, node->start->x);
    
    node->player = node->start;
    
    printf("Lancement du BFS...\n");
    node->c_bfs = 0;
    node->e_bfs = 0;
    bfs(node->visited, node, (*node->start));
    printf("BFS terminé, collectibles atteints: %d/%d, exit atteint: %d/%d\n", 
           node->c_bfs, node->c_total, node->e_bfs, node->e_total);
    
    if (node->c_total != node->c_bfs || node->e_total != node->e_bfs) 
    {
        printf("Err:tous les collectibles ou la sortie sont pas accessibles\n");
        free_elements(node);
    }
    
    printf("Map vérifiée, lancement du jeu...\n");
}*/

void	init_map(t_map *node)
{
	ssize_t	bytes_read;

	node->fd = open(node->file_path, O_RDONLY);
	if (node->fd < 0)
		free_elements(node);
	node->map_str = malloc(sizeof(char) * 16384);
	if (!node->map_str)
		free_elements(node);
	bytes_read = read(node->fd, node->map_str, 16384);
	if (bytes_read <= 0)
		free_elements(node);
	node->map_str[bytes_read] = '\0';
	node->map = ft_split(node->map_str, '\n');
	node->visited = ft_split(node->map_str, '\n');
	if (!node->map || !node->visited)
		free_elements(node);
	node->height = array_size(node->map);
	node->width = ft_strlen(node->map[0]);
}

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

void	find_start(char **map, t_map *node)
{
	int		i;
	int		j;
	t_pos	*start;

	start = malloc(sizeof(t_pos));
	if (!start)
		free_elements(node);
	i = 0;
	while (map[i])
	{
		j = 0;
		while (map[i][j])
		{
			if (map[i][j] == 'P')
			{
				start->y = i;
				start->x = j;
			}
			j++;
		}
		i++;
	}
	node->start = start;
}
