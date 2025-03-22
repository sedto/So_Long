/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   movement.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: dibsejra <dibsejra@student.42lausanne.c    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/03/21 17:45:28 by dibsejra          #+#    #+#             */
/*   Updated: 2025/03/22 23:05:19 by dibsejra         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "so_long.h"

/* Déplace le joueur vers le haut si possible */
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
}

/* Déplace le joueur vers le bas si possible */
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
}

/* Déplace le joueur vers la gauche si possible */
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
}

/* Déplace le joueur vers la droite si possible */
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
}
