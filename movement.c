/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   movement.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: dibsejra <dibsejra@student.42lausanne.c    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/03/21 17:45:28 by dibsejra          #+#    #+#             */
/*   Updated: 2025/03/26 15:34:21 by dibsejra         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "so_long.h"

/*
* Updates the player's coordinates
*/
void	update_player_position(t_data *var, int new_y, int new_x)
{
	var->node->player->y = new_y;
	var->node->player->x = new_x;
}

/*
* Moves the player upward if possible
* Modified: Now directly processes movement without calling render_map
*/
void	move_up(t_data *var)
{
	int	y;
	int	x;
	int	new_y;

	y = var->node->player->y;
	x = var->node->player->x;
	new_y = y - 1;
	if (var->node->map[new_y][x] == '1')
		return ;
	if (var->node->map[new_y][x] == 'E')
		process_exit(var, new_y, x);
	else
		process_movement(var, new_y, x);
	ft_printf("move count: %d\n", var->node->move_count);
}

/*
* Moves the player downward if possible
* Modified: Now directly processes movement without calling render_map
*/
void	move_down(t_data *var)
{
	int	y;
	int	x;
	int	new_y;

	y = var->node->player->y;
	x = var->node->player->x;
	new_y = y + 1;
	if (var->node->map[new_y][x] == '1')
		return ;
	if (var->node->map[new_y][x] == 'E')
		process_exit(var, new_y, x);
	else
		process_movement(var, new_y, x);
	ft_printf("move count: %d\n", var->node->move_count);
}

/*
* Moves the player to the left if possible
* Modified: Now directly processes movement without calling render_map
*/
void	move_left(t_data *var)
{
	int	y;
	int	x;
	int	new_x;

	y = var->node->player->y;
	x = var->node->player->x;
	new_x = x - 1;
	if (var->node->map[y][new_x] == '1')
		return ;
	if (var->node->map[y][new_x] == 'E')
		process_exit(var, y, new_x);
	else
		process_movement(var, y, new_x);
	ft_printf("move count: %d\n", var->node->move_count);
}

/*
* Moves the player to the right if possible
* Modified: Now directly processes movement without calling render_map
*/
void	move_right(t_data *var)
{
	int	y;
	int	x;
	int	new_x;

	y = var->node->player->y;
	x = var->node->player->x;
	new_x = x + 1;
	if (var->node->map[y][new_x] == '1')
		return ;
	if (var->node->map[y][new_x] == 'E')
		process_exit(var, y, new_x);
	else
		process_movement(var, y, new_x);
	ft_printf("move count: %d\n", var->node->move_count);
}
