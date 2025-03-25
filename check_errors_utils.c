/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   check_errors_utils.c                               :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: dibsejra <dibsejra@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/03/22 15:39:43 by dibsejra          #+#    #+#             */
/*   Updated: 2025/03/25 17:29:05 by dibsejra         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "so_long.h"

/*
* Verifies that there is exactly one player
  One exit, and at least one collectible
*/
void	check_pec(t_map *node)
{
	if (node->p_total != 1)
	{
		ft_printf("Error\nThe map must contain exactly 1 starting");
		ft_printf(" position (P)\n");
		free_elements(node);
	}
	if (node->e_total != 1)
	{
		ft_printf("Error\nThe map must contain exactly 1 exit (E)\n");
		free_elements(node);
	}
	if (node->c_total < 1)
	{
		ft_printf("Error\nThe map must contain at least 1 collectible (C)\n");
		free_elements(node);
	}
}

/*
* Checks horizontal walls (top and bottom of the map)
*/
static void	check_horizontal_borders(t_map *node, int map_height, int map_width)
{
	int	i;

	i = 0;
	while (i < map_width)
	{
		if (node->map[0][i] != '1' || node->map[map_height - 1][i] != '1')
		{
			ft_printf("Error\nThe map must be surrounded by walls\n");
			free_elements(node);
		}
		i++;
	}
}

/*
* Checks vertical walls (left and right of the map)
*/
static void	check_vertical_borders(t_map *node, int map_height, int map_width)
{
	int	i;

	i = 1;
	while (i < map_height)
	{
		if (node->map[i][0] != '1' || node->map[i][map_width - 1] != '1')
		{
			ft_printf("Error\nThe map must be surrounded by walls\n");
			free_elements(node);
		}
		i++;
	}
}

/*
* Verifies that the map is surrounded by walls (character '1')
*/
void	check_borders(t_map *node, int map_height, int map_width)
{
	check_horizontal_borders(node, map_height, map_width);
	check_vertical_borders(node, map_height, map_width);
}
