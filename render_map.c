/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   render_map.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: dibsejra <dibsejra@student.42lausanne.c    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/03/22 15:50:10 by dibsejra          #+#    #+#             */
/*   Updated: 2025/03/26 11:31:45 by dibsejra         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "so_long.h"

/*
* Dessine les éléments du jeu à la position spécifiée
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
* Dessine tous les éléments de la carte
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
* Itère à travers la carte et rend le jeu
*/
void	render_map(t_data *var, t_map *node)
{
	check_collectibles(node, node->c_total, node->exit);
	draw_all_elements(var, node);
}
