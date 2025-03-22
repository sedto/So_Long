/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   draw.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: dibsejra <dibsejra@student.42lausanne.c    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/03/21 18:04:10 by dibsejra          #+#    #+#             */
/*   Updated: 2025/03/22 15:23:20 by dibsejra         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "so_long.h"

/*
draws the player on the map in the correct position
given by the coordinates i and j
*/
void	draw_player(t_data *var, int i, int j)
{
	render_xpm(var, PLAYERPATH, j * 32, i * 32);
}

/*
draws the collectibles on the map in the correct position
given by the coordinates i and j
*/
void	draw_collectible(t_data *var, int i, int j)
{
	render_xpm(var, OBJPATH, j * 32, i * 32);
}

/*
draws walls on the map in the correct position
given by the coordinates i and j
*/
void	draw_wall(t_data *var, int i, int j)
{
	int	width;
	int	height;

	width = 32;
	height = 32;
	var->wall_ptr = mlx_xpm_file_to_image(var->mlx, WALLPATH, &width, &height);
	mlx_put_image_to_window(var->mlx, var->win, var->wall_ptr, j * 32, i * 32);
	mlx_destroy_image(var->mlx, var->wall_ptr);
}

/*
draws the exit on the map in the correct position
given by the coordinates i and j
*/
void	draw_exit(t_data *var, int i, int j)
{
	int	width;
	int	height;

	width = 32;
	height = 32;
	var->exit_ptr = mlx_xpm_file_to_image(var->mlx, EXITPATH, &width, &height);
	mlx_put_image_to_window(var->mlx, var->win, var->exit_ptr, j * 32, i * 32);
	mlx_destroy_image(var->mlx, var->exit_ptr);
}

/*
draws background tiles on the map in the correct position
given by the coordinates i and j
*/
void	draw_bg(t_data *var, int i, int j)
{
	int	width;
	int	height;

	width = 32;
	height = 32;
	var->bg_ptr = mlx_xpm_file_to_image(var->mlx, BGPATH, &width, &height);
	mlx_put_image_to_window(var->mlx, var->win, var->bg_ptr, j * 32, i * 32);
	mlx_destroy_image(var->mlx, var->bg_ptr);
}

/*
draws the player on the image buffer in the correct position
given by the coordinates i and j
*/
void	draw_player_to_image(t_data *var, int i, int j)
{
	render_xpm_to_image(var, PLAYERPATH, j * 32, i * 32);
}

/*
draws the collectibles on the image buffer in the correct position
given by the coordinates i and j
*/
void	draw_collectible_to_image(t_data *var, int i, int j)
{
	render_xpm_to_image(var, OBJPATH, j * 32, i * 32);
}

/*
draws walls on the image buffer in the correct position
given by the coordinates i and j
*/
void	draw_wall_to_image(t_data *var, int i, int j)
{
	render_xpm_to_image(var, WALLPATH, j * 32, i * 32);
}

/*
draws the exit on the image buffer in the correct position
given by the coordinates i and j
*/
void	draw_exit_to_image(t_data *var, int i, int j)
{
	render_xpm_to_image(var, EXITPATH, j * 32, i * 32);
}

/*
draws background tiles on the image buffer in the correct position
given by the coordinates i and j
*/
void	draw_bg_to_image(t_data *var, int i, int j)
{
	render_xpm_to_image(var, BGPATH, j * 32, i * 32);
}
