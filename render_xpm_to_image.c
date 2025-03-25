/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   render_xpm_to_image.c                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: dibsejra <dibsejra@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/03/22 15:50:10 by dibsejra          #+#    #+#             */
/*   Updated: 2025/03/25 17:26:39 by dibsejra         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "so_long.h"

/*
* Copies a pixel from the source image to the destination image
*/
static void	copy_pixel(t_data *var, t_img_data *xpm, int pos[4])
{
	int	pixel;
	int	color;
	int	dest_pixel;
	int	s_x;
	int	s_y;

	s_x = pos[2];
	s_y = pos[3];
	pixel = (pos[1] * xpm->size_line) + (pos[0] * (xpm->bpp / 8));
	color = *(int *)(xpm->addr + pixel);
	if ((color & 0xFF000000) != 0xFF000000)
	{
		dest_pixel = ((s_y + pos[1]) * var->size_line)
			+ ((s_x + pos[0]) * (var->bpp / 8));
		*(int *)(var->addr + dest_pixel) = color;
	}
}

/*
* Processes all pixels of an xpm image
*/
static void	process_xpm_pixels(t_data *var, t_img_data *xpm, int s_x, int s_y)
{
	int	x;
	int	y;
	int	width;
	int	height;
	int	pos[4];

	width = 32;
	height = 32;
	x = 0;
	while (x < width)
	{
		y = 0;
		while (y < height)
		{
			pos[0] = x;
			pos[1] = y;
			pos[2] = s_x;
			pos[3] = s_y;
			copy_pixel(var, xpm, pos);
			y++;
		}
		x++;
	}
}

/*
* Renders xpm images pixel by pixel to an image buffer (supporting transparency)
*/
void	render_xpm_to_image(t_data *var, char *path, int s_x, int s_y)
{
	t_img_data	xpm;

	xpm = init_xpm_image(var, path);
	if (!xpm.addr)
		return ;
	process_xpm_pixels(var, &xpm, s_x, s_y);
	mlx_destroy_image(var->mlx, xpm.img_ptr);
}
