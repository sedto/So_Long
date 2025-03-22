/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   so_long.h                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: dibsejra <dibsejra@student.42lausanne.c    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/03/02 23:42:42 by dibsejra          #+#    #+#             */
/*   Updated: 2025/03/22 15:22:35 by dibsejra         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef SO_LONG_H
# define SO_LONG_H
# include "mlx/mlx.h"
# include <stdio.h>
# include <stdlib.h>
# include <unistd.h>
# include <fcntl.h>
# include "libft/libft.h"
# include "printf/ft_printf.h"

/* Définition de BUFFER_SIZE nécessaire pour map_utils.c */
# ifndef BUFFER_SIZE
#  define BUFFER_SIZE 1024
# endif

/* Ne pas inclure GNL ici, nous allons juste déclarer les fonctions dont on a besoin */
char	*get_next_line(int fd);

# define TILE_SIZE 32

/* Définition des touches */
# define ESC_KEY 65307
# define W_KEY 119
# define A_KEY 97
# define S_KEY 115
# define D_KEY 100

/* Chemins des images XPM */
# define PLAYERPATH "./sprites/player.xpm"
# define WALLPATH "./sprites/wall.xpm"
# define EXITPATH "./sprites/exit.xpm"
# define OBJPATH "./sprites/collectible.xpm"
# define BGPATH "./sprites/floor.xpm"

/* Structures */

//Définition de la structure pour stocker les coordonnées
typedef struct s_pos
{
	int	y;
	int	x;
}	t_pos;

//Définition de la structure pour toutes les données liées à la carte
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

//Définition de la structure pour mlx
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

/* Prototypes des fonctions */

/* main.c */
void	init_node(t_map *node);

/* utils.c */
int		array_size(char **array);
int		ft_mystrlen(char *str);
int		valid_char(t_map *node, char c);
void	store_exit(t_map *node, int i, int j);

/* init.c */
int		close_window(t_data *data);
int		key_hook(int keycode, t_data *var);
void	init_data(t_data *var);
int		init_game(t_map *node);

/* render.c */
void	check_collectibles(t_map *node, int c_total, t_pos *exit);
void	render_map(t_data *var, t_map *node);
void	render_xpm(t_data *var, char *path, int s_x, int s_y);
void	render_end(t_data *var);
void	render_xpm_to_image(t_data *var, char *path, int s_x, int s_y);

/* draw.c */
void	draw_player(t_data *var, int i, int j);
void	draw_collectible(t_data *var, int i, int j);
void	draw_wall(t_data *var, int i, int j);
void	draw_exit(t_data *var, int i, int j);
void	draw_bg(t_data *var, int i, int j);
void	draw_player_to_image(t_data *var, int i, int j);
void	draw_collectible_to_image(t_data *var, int i, int j);
void	draw_wall_to_image(t_data *var, int i, int j);
void	draw_exit_to_image(t_data *var, int i, int j);
void	draw_bg_to_image(t_data *var, int i, int j);

/* movement.c */
void	move_up(t_data *var);
void	move_down(t_data *var);
void	move_left(t_data *var);
void	move_right(t_data *var);

/* bfs.c */
void	bfs(char **visited, t_map *node, t_pos start);
int		valid_pos(int row, int column, t_map *node, char **map_copy);

/* check_errors.c */
void	arg_check(int argc, char **argv);
void	line_len_check(t_map *node);
void	char_check(t_map *node);
void	check_pec(t_map *node);
void	check_borders(t_map *node, int map_height, int map_width);

/* map_utils.c */
void	map_check(t_map *node);
void	init_map(t_map *node);
int		count_lines(int *fd, char *map_path);
void	find_start(char **map, t_map *node);

/* free.c */
void	free_elements(t_map *node);
void	free_map(char **map);

#endif