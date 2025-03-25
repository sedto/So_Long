/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   render_map.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: dibsejra <dibsejra@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/03/22 15:50:10 by dibsejra          #+#    #+#             */
/*   Updated: 2025/03/25 17:27:14 by dibsejra         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "so_long.h"

/*
* Draws game elements at the specified position
*/
static void	draw_game_elements(t_data *var, t_map *node, int i, int j)
{
	if (node->map[i][j] != '1')
		draw_bg_to_image(var, i, j);
	if (node->map[i][j] == '1')
		draw_wall_to_image(var, i, j);
	else if (node->map[i][j] == 'E' && node->c_total == 0)
		draw_exit_to_image(var, i, j);
	else if (node->map[i][j] == 'C')
		draw_collectible_to_image(var, i, j);
	else if (node->map[i][j] == 'P')
		draw_player_to_image(var, i, j);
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
* Restores original image data
*/
static void	restore_image_data(t_data *var, t_img_data *orig)
{
	var->img_ptr = orig->img_ptr;
	var->addr = orig->addr;
	var->bpp = orig->bpp;
	var->size_line = orig->size_line;
	var->endian = orig->endian;
}

/*
* Iterates through the map and renders the game
* making sure to draw the background on all tiles other than walls
*/
void	render_map(t_data *var, t_map *node)
{
	t_img_data	img;
	t_img_data	orig;

	prepare_render_image(var, node, &img, &orig);
	check_collectibles(node, node->c_total, node->exit);
	draw_all_elements(var, node);
	mlx_put_image_to_window(var->mlx, var->win, img.img_ptr, 0, 0);
	restore_image_data(var, &orig);
	mlx_destroy_image(var->mlx, img.img_ptr);
}
