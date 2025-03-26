/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   render.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: dibsejra <dibsejra@student.42lausanne.c    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/03/21 17:44:41 by dibsejra          #+#    #+#             */
/*   Updated: 2025/03/26 15:57:55 by dibsejra         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "so_long.h"

/*
* Draws game elements at the specified position
*/
static void	draw_game_elements(t_data *var, t_map *node, int i, int j)
{
	mlx_put_image_to_window(var->mlx, var->win, var->sprites->bg,
		j * 32, i * 32);
	if (node->map[i][j] == '1')
		mlx_put_image_to_window(var->mlx, var->win, var->sprites->wall,
			j * 32, i * 32);
	else if (node->map[i][j] == 'E' && node->c_total == 0)
		mlx_put_image_to_window(var->mlx, var->win, var->sprites->exit,
			j * 32, i * 32);
	else if (node->map[i][j] == 'C')
		mlx_put_image_to_window(var->mlx, var->win, var->sprites->collectible,
			j * 32, i * 32);
	else if (node->map[i][j] == 'P')
		mlx_put_image_to_window(var->mlx, var->win, var->sprites->player,
			j * 32, i * 32);
}

/*
* Draws all elements of the map
*/
static void	draw_all_elements(t_data *var, t_map *node)
{
	int	i;
	int	j;

	i = 0;
	while (i < node->height)
	{
		j = 0;
		while (j < node->width)
		{
			draw_game_elements(var, node, i, j);
			j++;
		}
		i++;
	}
}
/*
* Checks if all collectibles have been collected
* If so, updates the exit tile to 'E'
* when c_total reaches 0
*/

void	check_collectibles(t_map *node, int c_total, t_pos *exit)
{
	if (c_total == 0)
	{
		node->map[exit->y][exit->x] = 'E';
	}
}

/*
* Iterates through the map and renders the game
*/
void	render_map(t_data *var, t_map *node)
{
	check_collectibles(node, node->c_total, node->exit);
	draw_all_elements(var, node);
}
