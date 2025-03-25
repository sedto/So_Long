/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   map_utils.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: dibsejra <dibsejra@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/03/03 00:53:44 by dibsejra          #+#    #+#             */
/*   Updated: 2025/03/25 17:25:24 by dibsejra         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "so_long.h"

/*
* Verifies if the map is valid by performing several checks:
* - The map is rectangular
* - There is one player, one exit, and at least one collectible
* - The map borders are closed (surrounded by walls)
* - All collectibles and the exit are reachable from the starting position
*/
void	map_check(t_map *node)
{
	init_map(node);
	line_len_check(node);
	char_check(node);
	check_borders(node, node->height, node->width);
	find_start(node->map, node);
	node->player = node->start;
	bfs(node->visited, node, (*node->start));
	if (node->c_total != node->c_bfs || node->e_total != node->e_bfs)
	{
		ft_printf("Error\nImpossible path to all collectibles");
		ft_printf(" or exit\n");
		free_elements(node);
	}
	node->map[node->exit->y][node->exit->x] = 'E';
}
