/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   map_utils.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: dibsejra <dibsejra@student.42lausanne.c    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/03/03 00:53:44 by dibsejra          #+#    #+#             */
/*   Updated: 2025/03/22 16:12:22 by dibsejra         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "so_long.h"

/*
* Vérifie si la carte est valide en effectuant plusieurs vérifications :
* - La carte est rectangulaire
* - Il y a un joueur, une sortie et au moins un collectible
* - Les bords de la carte sont fermés (entourés de murs)
*/
void	map_check(t_map *node)
{
	init_map(node);
	line_len_check(node);
	char_check(node);
	check_borders(node, node->height, node->width);
	find_start(node->map, node);
	node->player = node->start;
	bfs(node->visited, node, (*node->start));
	if (node->c_total != node->c_bfs || node->e_total != node->e_bfs)
	{
		ft_printf("Error\nChemin impossible vers tous les collectibles");
		ft_printf(" ou la sortie\n");
		free_elements(node);
	}
	node->map[node->exit->y][node->exit->x] = 'E';
}
