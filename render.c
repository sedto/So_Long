/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   render.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: dibsejra <dibsejra@student.42lausanne.c    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/03/21 17:44:41 by dibsejra          #+#    #+#             */
/*   Updated: 2025/03/22 15:22:45 by dibsejra         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "so_long.h"
/*
checks if all collectibles in the game have been collected
if yes, it changes the exit tile to 'E'
*/
void	check_collectibles(t_map *node, int c_total, t_pos *exit)
{
	if (c_total == 0)
	{
		node->map[exit->y][exit->x] = 'E';
	}
}

/*
iterates through the map and renders the game
making sure to draw thebackground on all tiles other than walls
*/
void	render_map(t_data *var, t_map *node)
{
	int		i;
	int		j;
	int		width;
	int		height;
	void	*img_ptr;
	char	*img_addr;
	int		bpp;
	int		size_line;
	int		endian;
	void	*orig_img_ptr;
	char	*orig_addr;
	int		orig_bpp;
	int		orig_size_line;
	int		orig_endian;

	width = node->width * 32;
	height = node->height * 32;
	img_ptr = mlx_new_image(var->mlx, width, height);
	img_addr = mlx_get_data_addr(img_ptr, &bpp, &size_line, &endian);
	orig_img_ptr = var->img_ptr;
	orig_addr = var->addr;
	orig_bpp = var->bpp;
	orig_size_line = var->size_line;
	orig_endian = var->endian;
	var->img_ptr = img_ptr;
	var->addr = img_addr;
	var->bpp = bpp;
	var->size_line = size_line;
	var->endian = endian;
	check_collectibles(node, node->c_total, node->exit);
	i = 0;
	while (i < node->height)
	{
		j = 0;
		while (j < node->width)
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
			j++;
		}
		i++;
	}
	mlx_put_image_to_window(var->mlx, var->win, img_ptr, 0, 0);
	var->img_ptr = orig_img_ptr;
	var->addr = orig_addr;
	var->bpp = orig_bpp;
	var->size_line = orig_size_line;
	var->endian = orig_endian;
	mlx_destroy_image(var->mlx, img_ptr);
}

/*
Renders xpm images pixel by pixel (ignoring transparent pixels)
mlx_xpm_file_to_image & mlx_put_image_to_window had issues with transparency
*/
void	render_xpm(t_data *var, char *path, int s_x, int s_y)
{
	int	width;
	int	height;
	int	x;
	int	y;

	var->img_ptr = mlx_xpm_file_to_image(var->mlx, path, &width, &height);
	var->addr = mlx_get_data_addr(var->img_ptr, &var->bpp,
			&var->size_line, &var->endian);
	x = 0;
	while (x < width)
	{
		y = 0;
		while (y < height)
		{
			var->pixel = (y * var->size_line) + (x * (var->bpp / 8));
			var->color = *(int *)(var->addr + var->pixel);
			if ((var->color & 0xFF000000) != 0xFF000000)
				mlx_pixel_put(var->mlx, var->win, s_x + x, s_y + y, var->color);
			y++;
		}
		x++;
	}
	mlx_destroy_image(var->mlx, var->img_ptr);
}

/*
renders the end screen when the player reaches the exit
*/
void	render_end(t_data *var)
{
	mlx_clear_window(var->mlx, var->win);
	mlx_string_put(var->mlx, var->win,
		100, 100, 0x00346B31, "You have reached the exit!");
	mlx_string_put(var->mlx, var->win,
		100, 140, 0x00734F26, "Press ESC to exit");
}

/*
Renders xpm images pixel by pixel to an image buffer (supporting transparency)
*/
void	render_xpm_to_image(t_data *var, char *path, int s_x, int s_y)
{
	int		width;
	int		height;
	void	*xpm_img;
	char	*xpm_addr;
	int		xpm_bpp;
	int		xpm_size_line;
	int		xpm_endian;
	int		x;
	int		y;
	int		pixel;
	int		color;
	int		dest_pixel;

	xpm_img = mlx_xpm_file_to_image(var->mlx, path, &width, &height);
	if (!xpm_img)
		return ;
	xpm_addr = mlx_get_data_addr(xpm_img, &xpm_bpp, &xpm_size_line, &xpm_endian);
	x = 0;
	while (x < width)
	{
		y = 0;
		while (y < height)
		{
			pixel = (y * xpm_size_line) + (x * (xpm_bpp / 8));
			color = *(int *)(xpm_addr + pixel);
			if ((color & 0xFF000000) != 0xFF000000)
			{
				dest_pixel = ((s_y + y) * var->size_line)
					+ ((s_x + x) * (var->bpp / 8));
				*(int *)(var->addr + dest_pixel) = color;
			}
			y++;
		}
		x++;
	}
	mlx_destroy_image(var->mlx, xpm_img);
}
