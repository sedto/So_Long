/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   render_xpm.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: dibsejra <dibsejra@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/03/22 15:50:10 by dibsejra          #+#    #+#             */
/*   Updated: 2025/03/25 17:26:28 by dibsejra         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "so_long.h"

/*
* Initializes and loads the XPM image
*/
t_img_data	init_xpm_image(t_data *var, char *path)
{
	t_img_data	xpm;
	int			width;
	int			height;

	width = 0;
	height = 0;
	xpm.img_ptr = mlx_xpm_file_to_image(var->mlx, path, &width, &height);
	if (!xpm.img_ptr)
	{
		xpm.addr = NULL;
		return (xpm);
	}
	xpm.addr = mlx_get_data_addr(xpm.img_ptr, &xpm.bpp,
			&xpm.size_line, &xpm.endian);
	return (xpm);
}

/*
* Renders xpm images pixel by pixel (ignoring transparent pixels)
* mlx_xpm_file_to_image & mlx_put_image_to_window had issues with transparency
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
