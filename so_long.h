/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   so_long.h                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: dibsejra <dibsejra@student.42lausanne.c    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/03/02 23:09:19 by dibsejra          #+#    #+#             */
/*   Updated: 2025/03/26 15:33:41 by dibsejra         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef SO_LONG_H
# define SO_LONG_H

# include "mlx/mlx.h"
# include <stdlib.h>
# include <unistd.h>
# include <fcntl.h>
# include <stdio.h>
# include <string.h>
# include <sys/time.h>
# include "libft/libft.h"
# include "printf/ft_printf.h"

/* Définition de BUFFER_SIZE nécessaire pour map_utils.c */
# ifndef BUFFER_SIZE
#  define BUFFER_SIZE 1024
# endif

/* Ne pas inclure GNL ici, nous allons juste déclarer les fonctions */
char	*get_next_line(int fd);

# define TILE_SIZE 32

/* Définition des touches */
# define ESC_KEY 65307
# define W_KEY 119
# define A_KEY 97
# define S_KEY 115
# define D_KEY 100

/* Définition du temps minimum entre mouvements (en ms) */
# define MIN_MOVE_INTERVAL 100

/* Chemins des images XPM */
# define PLAYERPATH "./sprites/player.xpm"
# define WALLPATH "./sprites/wall.xpm"
# define OBJPATH "./sprites/collectible.xpm"
# define EXITPATH "./sprites/exit.xpm"
# define BGPATH "./sprites/floor.xpm"

/* Structures */

//Définition de la structure pour stocker les coordonnées
typedef struct s_pos
{
	int	y;
	int	x;
}	t_pos;

//Définition de la structure pour la file BFS
typedef struct s_queue
{
	int	y;
	int	x;
}	t_queue;

//Définition de la structure pour les sprites
typedef struct s_sprites
{
	void	*player;
	void	*wall;
	void	*bg;
	void	*collectible;
	void	*exit;
	int		img_width;
	int		img_height;
}	t_sprites;

//Définition de la structure pour toutes les données liées à la carte
typedef struct s_map
{
	char	*file_path;
	int		fd;
	char	*map_str;
	char	**map;
	char	**visited;
	int		width;
	int		height;
	int		p_total;
	int		e_total;
	int		c_total;
	int		e_bfs;
	int		c_bfs;
	int		move_count;
	t_pos	*player;
	t_pos	*exit;
	t_pos	*start;
}	t_map;

//Définition de la structure pour mlx
typedef struct s_data
{
	void		*mlx;
	void		*win;
	void		*img_ptr;
	void		*wall_ptr;
	void		*exit_ptr;
	void		*bg_ptr;
	char		*addr;
	int			bpp;
	int			size_line;
	int			endian;
	t_map		*node;
	t_sprites	*sprites;
	int			processing_key;
	long		last_move_time;
}	t_data;

/* Functions in init.c */
int		close_window(t_data *data);
int		key_hook(int keycode, t_data *var);
void	init_data(t_data *var);
int		init_game(t_map *node);

/* Functions in map_utils.c */
void	map_check(t_map *node);

/* Functions in map_utils_init.c */
void	init_map(t_map *node);

/* Functions in utils.c */
int		array_size(char **array);
int		ft_mystrlen(char *str);
int		valid_char(t_map *node, char c);
void	store_exit(t_map *node, int i, int j);

/* Functions in check_errors.c */
void	arg_check(int argc, char **argv);
void	line_len_check(t_map *node);
void	char_check(t_map *node);

/* Functions in check_errors_utils.c */
void	check_pec(t_map *node);
void	check_borders(t_map *node, int map_height, int map_width);

/* Functions in render.c */
void	check_collectibles(t_map *node, int c_total, t_pos *exit);

/* Functions in render_map.c */
void	render_map(t_data *var, t_map *node);

/* Functions in sprites.c */
void	free_sprites(t_data *var);
int		load_sprites(t_data *var);

/* Functions in movement.c */
void	update_player_position(t_data *var, int new_y, int new_x);
void	move_up(t_data *var);
void	move_down(t_data *var);
void	move_left(t_data *var);
void	move_right(t_data *var);

/* Functions in movement_utils.c */
void	collect_item(t_data *var, int new_y, int new_x);
void	move_to_empty(t_data *var, int new_y, int new_x);
void	process_movement(t_data *var, int new_y, int new_x);
void	process_exit(t_data *var, int new_y, int new_x);

/* Functions in free.c */
void	free_elements(t_map *node);
void	free_map(char **map);

/* Functions in main.c */
void	init_node(t_map *node);

/* Functions in map_utils_extra.c */
int		count_lines(int *fd, char *map_path);
void	find_start(char **map, t_map *node);

/* Functions in bfs.c */
void	bfs(char **visited, t_map *node, t_pos start);

/* Functions in bfs_utils.c */
void	set_direction(int *data, int dir);
void	check_neighbor(t_map *n, char **v, t_queue *q, int *data);
int		valid_pos(int row, int column, t_map *node, char **map_copy);

#endif