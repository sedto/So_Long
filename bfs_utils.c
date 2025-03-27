/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   bfs_utils.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: dibsejra <dibsejra@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/03/21 18:04:36 by dibsejra          #+#    #+#             */
/*   Updated: 2025/03/27 14:14:31 by dibsejra         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "so_long.h"

/*
* Sets the direction offset for checking adjacent cells
* 0: up, 1: down, 2: left, 3: right
*/
void	set_direction(int *data, int dir)
{
	if (dir == 0)
	{
		data[2] = -1;
		data[3] = 0;
	}
	else if (dir == 1)
	{
		data[2] = 1;
		data[3] = 0;
	}
	else if (dir == 2)
	{
		data[2] = 0;
		data[3] = -1;
	}
	else
	{
		data[2] = 0;
		data[3] = 1;
	}
}

/*
* Checks if a neighboring cell is valid to visit
* and adds it to the queue if it is
*/
void	check_neighbor(t_map *n, char **v, t_queue *q, int *data)
{
	int	cy;
	int	cx;
	int	ny;
	int	nx;

	cy = q[data[0]].y;
	cx = q[data[0]].x;
	ny = cy + data[2];
	nx = cx + data[3];
	if (ny >= 0 && ny < n->height && nx >= 0 && nx < n->width)
	{
		if (v[ny][nx] != 'v' && v[ny][nx] != '1')
		{
			v[ny][nx] = 'v';
			q[data[1]].y = ny;
			q[data[1]].x = nx;
			data[1]++;
		}
	}
}

/*
* Checks if a position is valid to move to
* based on its coordinates and content
*/
int	valid_pos(int row, int column, t_map *node, char **map_copy)
{
	int		valid;
	char	current;

	valid = 0;
	current = map_copy[row][column];
	if (row >= 0 && row < node->height && column >= 0 && column < node->width)
		valid = 1;
	if (current == '1' || current == 'v')
		valid = 0;
	if (valid)
		return (1);
	return (0);
}
