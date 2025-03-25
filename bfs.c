/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   bfs.c                                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: dibsejra <dibsejra@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/03/21 18:04:36 by dibsejra          #+#    #+#             */
/*   Updated: 2025/03/25 17:26:05 by dibsejra         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "so_long.h"

/*
* Adds a position to the queue
*/
static void	add_to_queue(t_queue *q, int *rear, int y, int x)
{
	q[*rear].y = y;
	q[*rear].x = x;
	(*rear)++;
}

/*
* Checks the current position for collectibles or exit
*/
static void	check_curr_pos(t_map *node, int y, int x)
{
	if (node->map[y][x] == 'C')
		node->c_bfs++;
	if (node->map[y][x] == 'E')
		node->e_bfs++;
}

/*
* Processes all directions around the current position
*/
static void	process_all_dirs(t_map *n, char **v, t_queue *q, int *info)
{
	int	data[4];
	int	i;

	data[0] = info[0];
	data[1] = info[1];
	i = 0;
	while (i < 4)
	{
		set_direction(data, i);
		check_neighbor(n, v, q, data);
		i++;
	}
	info[1] = data[1];
}

/*
* Implements the breadth-first search algorithm to check if all collectibles 
* and the exit are reachable from the starting position
*/
void	bfs(char **visited, t_map *node, t_pos start)
{
	t_queue	*queue;
	int		info[2];

	queue = malloc(sizeof(t_queue) * (node->height * node->width));
	if (!queue)
	{
		ft_printf("Error\nMemory allocation failed for BFS\n");
		free_elements(node);
		exit(1);
	}
	info[0] = 0;
	info[1] = 0;
	add_to_queue(queue, &info[1], start.y, start.x);
	visited[start.y][start.x] = 'v';
	while (info[0] < info[1])
	{
		check_curr_pos(node, queue[info[0]].y, queue[info[0]].x);
		process_all_dirs(node, visited, queue, info);
		info[0]++;
	}
	free(queue);
}
