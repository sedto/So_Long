/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   movement_utils.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: dibsejra <dibsejra@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/03/22 23:30:15 by dibsejra          #+#    #+#             */
/*   Updated: 2025/03/25 15:56:19 by dibsejra         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "so_long.h"

/* Met à jour les coordonnées du joueur */
void	update_player_position(t_data *var, int new_y, int new_x)
{
	var->node->player->y = new_y;
	var->node->player->x = new_x;
}

/* Traite le cas où le joueur ramasse un collectible */
void	collect_item(t_data *var, int new_y, int new_x)
{
	var->node->map[new_y][new_x] = 'P';
	update_player_position(var, new_y, new_x);
	var->node->c_total--;
}

/* Traite le déplacement vers une case vide */
void	move_to_empty(t_data *var, int new_y, int new_x)
{
	var->node->map[new_y][new_x] = 'P';
	update_player_position(var, new_y, new_x);
}

/* Traite le déplacement après vérification de validité */
void	process_movement(t_data *var, int new_y, int new_x)
{
	int	y;
	int	x;

	y = var->node->player->y;
	x = var->node->player->x;
	var->node->map[y][x] = '0';
	if (var->node->map[new_y][new_x] == '0')
		move_to_empty(var, new_y, new_x);
	else if (var->node->map[new_y][new_x] == 'C')
		collect_item(var, new_y, new_x);
	var->node->move_count++;
	render_map(var, var->node);
}

/* Traite le cas où le joueur atteint la sortie */
void	process_exit(t_data *var, int new_y, int new_x)
{
	int	y;
	int	x;

	y = var->node->player->y;
	x = var->node->player->x;
	var->node->map[y][x] = '0';
	var->node->map[new_y][new_x] = 'P';
	update_player_position(var, new_y, new_x);
	var->node->move_count++;
	if (var->node->c_total == 0)
	{
		ft_printf("Félicitations! Vous avez terminé le niveau en %d coups.\n",
			var->node->move_count);
		close_window(var);
		exit(0);
	}
	render_map(var, var->node);
}
