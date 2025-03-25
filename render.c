/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   render.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: dibsejra <dibsejra@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/03/21 17:44:41 by dibsejra          #+#    #+#             */
/*   Updated: 2025/03/25 17:25:33 by dibsejra         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "so_long.h"

/*
* Checks if all collectibles in the game have been collected
* If yes, it changes the exit tile to 'E'
*/
void	check_collectibles(t_map *node, int c_total, t_pos *exit)
{
	if (c_total == 0)
	{
		node->map[exit->y][exit->x] = 'E';
	}
}

/*
* Prepares the image for map rendering
*/
void	prepare_render_image(t_data *var, t_map *node, t_img_data *img,
	t_img_data *orig)
{
	int	width;
	int	height;

	width = node->width * 32;
	height = node->height * 32;
	img->img_ptr = mlx_new_image(var->mlx, width, height);
	img->addr = mlx_get_data_addr(img->img_ptr, &img->bpp,
			&img->size_line, &img->endian);
	orig->img_ptr = var->img_ptr;
	orig->addr = var->addr;
	orig->bpp = var->bpp;
	orig->size_line = var->size_line;
	orig->endian = var->endian;
	var->img_ptr = img->img_ptr;
	var->addr = img->addr;
	var->bpp = img->bpp;
	var->size_line = img->size_line;
	var->endian = img->endian;
}
