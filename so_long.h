/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   so_long.h                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: dibsejra <dibsejra@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/03/02 23:42:42 by dibsejra          #+#    #+#             */
/*   Updated: 2025/03/21 18:02:46 by dibsejra         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef SO_LONG_H
# define SO_LONG_H
# include <mlx.h>
# include <stdio.h>
# include <stdlib.h>
# include <unistd.h>
# include <fcntl.h>
# include "GNL/get_next_line.h"
# include "printf/ft_printf.h"

# define TILE_SIZE 32

//define struct for storing coordinates
typedef struct s_pos
{
	int	y;
	int	x;
}	t_pos;

//define struct for all map related data
typedef struct s_map
{
	char	*file_path;
	char	*map_str;
	char	**map;
	char	**visited;
	int		fd;
	int		height;
	int		width;
	int		p_total;
	int		e_total;
	int		c_total;
	int		c_bfs;
	int		e_bfs;
	int		move_count;
	t_pos	*player;
	t_pos	*start;
	t_pos	*exit;
}	t_map;

//define struct for mlx
typedef struct s_data
{
	void	*mlx;
	void	*win;
	void	*img_ptr;
	void	*wall_ptr;
	void	*exit_ptr;
	void	*bg_ptr;
	t_map	*node;
	int		width;
	int		height;
	int		bpp;
	int		size_line;
	int		endian;
	int		pixel;
	int		color;
	char	*addr;
	char	*bg_addr;
	int		bg_bpp;
	int		bg_size_line;
	int		bg_endian;
}	t_data;



#endif