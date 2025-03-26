/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   render.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: dibsejra <dibsejra@student.42lausanne.c    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/03/21 17:44:41 by dibsejra          #+#    #+#             */
/*   Updated: 2025/03/26 11:35:21 by dibsejra         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "so_long.h"

/*
* Vérifie si tous les collectibles du jeu ont été collectés
* Si oui, modifie la tuile de sortie en 'E'
* Remarque: Cette fonction est maintenant appelée directement dans collect_item
* quand c_total devient 0
*/
void	check_collectibles(t_map *node, int c_total, t_pos *exit)
{
	if (c_total == 0)
	{
		node->map[exit->y][exit->x] = 'E';
	}
}
