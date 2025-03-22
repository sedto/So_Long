/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   render_map.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: dibsejra <dibsejra@student.42lausanne.c    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/03/22 15:50:10 by dibsejra          #+#    #+#             */
/*   Updated: 2025/03/22 22:32:52 by dibsejra         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "so_long.h"

/*
Dessine les éléments de jeu à la position spécifiée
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
Dessine tous les éléments de la carte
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
Restaure les données d'image originales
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
iterates through the map and renders the game
making sure to draw the background on all tiles other than walls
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

/*
renders the end screen when the player reaches the exit
*/
/*
renders the end screen when the player reaches the exit
*/
/* Affiche le message de fin de jeu quand le joueur atteint la sortie */
void	render_end(t_data *var)
{
	int	win_width;
	int	win_height;
	int	text_x;
	int	text_y;

	win_width = var->node->width * TILE_SIZE;
	win_height = var->node->height * TILE_SIZE;
	text_x = win_width / 2 - 100;
	text_y = win_height / 2 - 20;
	if (text_x < 10)
		text_x = 10;
	if (text_y < 10)
		text_y = 10;
	mlx_clear_window(var->mlx, var->win);
	mlx_string_put(var->mlx, var->win,
		text_x, text_y, 0x0027AE60, "You have reached the exit!");
	mlx_string_put(var->mlx, var->win,
		text_x, text_y + 40, 0x008B4513, "Press ESC to exit");
}
