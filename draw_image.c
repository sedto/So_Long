/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   draw_image.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: dibsejra <dibsejra@student.42lausanne.c    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/03/22 15:50:10 by dibsejra          #+#    #+#             */
/*   Updated: 2025/03/22 16:09:29 by dibsejra         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "so_long.h"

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
