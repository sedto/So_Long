/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   movement_utils.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: dibsejra <dibsejra@student.42lausanne.c    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/03/22 23:30:15 by dibsejra          #+#    #+#             */
/*   Updated: 2025/03/26 15:37:50 by dibsejra         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "so_long.h"

/*
* Handles the case where the player collects an item
* Modified: Now directly draws the changes
*/
void	collect_item(t_data *var, int new_y, int new_x)
{
	int	exit_y;
	int	exit_x;

	var->node->map[new_y][new_x] = 'P';
	update_player_position(var, new_y, new_x);
	var->node->c_total--;
	if (var->node->c_total == 0)
	{
		exit_y = var->node->exit->y;
		exit_x = var->node->exit->x;
		var->node->map[exit_y][exit_x] = 'E';
		mlx_put_image_to_window(var->mlx, var->win, var->sprites->bg,
			exit_x * 32, exit_y * 32);
		mlx_put_image_to_window(var->mlx, var->win, var->sprites->exit,
			exit_x * 32, exit_y * 32);
	}
}

/*
* Handles movement to an empty cell
* Modified: Only updates the map data, drawing handled by process_movement
*/
void	move_to_empty(t_data *var, int new_y, int new_x)
{
	var->node->map[new_y][new_x] = 'P';
	update_player_position(var, new_y, new_x);
}

/*
* Processes movement after validity check
* Modified: Now directly draws the changes to minimize flickering
*/
void	process_movement(t_data *var, int new_y, int new_x)
{
	int	old_y;
	int	old_x;

	old_y = var->node->player->y;
	old_x = var->node->player->x;
	var->node->map[old_y][old_x] = '0';
	mlx_put_image_to_window(var->mlx, var->win, var->sprites->bg,
		old_x * 32, old_y * 32);
	if (var->node->map[new_y][new_x] == '0')
		move_to_empty(var, new_y, new_x);
	else if (var->node->map[new_y][new_x] == 'C')
		collect_item(var, new_y, new_x);
	mlx_put_image_to_window(var->mlx, var->win, var->sprites->player,
		var->node->player->x * 32, var->node->player->y * 32);
	var->node->move_count++;
}

/*
* Check if player can exit and win the game
*/
void	check_win_condition(t_data *var, int old_y, int old_x)
{
	var->node->map[old_y][old_x] = '0';
	var->node->move_count++;
	ft_printf("Congratulations! You completed the level in %d moves.\n",
		var->node->move_count);
	close_window(var);
	exit(0);
}

/*
* Handles the case where the player reaches the exit
* Modified: Now directly draws the changes
*/
void	process_exit(t_data *var, int new_y, int new_x)
{
	int	old_y;
	int	old_x;
	int	exit_y;
	int	exit_x;

	old_y = var->node->player->y;
	old_x = var->node->player->x;
	exit_y = var->node->exit->y;
	exit_x = var->node->exit->x;
	if (new_y == exit_y && new_x == exit_x && var->node->c_total == 0)
		check_win_condition(var, old_y, old_x);
	var->node->map[old_y][old_x] = '0';
	var->node->map[new_y][new_x] = 'P';
	mlx_put_image_to_window(var->mlx, var->win, var->sprites->bg,
		old_x * 32, old_y * 32);
	update_player_position(var, new_y, new_x);
	mlx_put_image_to_window(var->mlx, var->win, var->sprites->player,
		var->node->player->x * 32, var->node->player->y * 32);
	var->node->move_count++;
}
