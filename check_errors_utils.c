/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   check_errors_utils.c                               :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: dibsejra <dibsejra@student.42lausanne.c    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/03/22 15:39:43 by dibsejra          #+#    #+#             */
/*   Updated: 2025/03/22 16:07:17 by dibsejra         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "so_long.h"

/*
* Vérifie qu'il y a exactement un joueur, une sortie et au moins un collectible
*/
void	check_pec(t_map *node)
{
	if (node->p_total != 1)
	{
		ft_printf("Error\nLa carte doit contenir exactement 1 position");
		ft_printf(" de départ (P)\n");
		free_elements(node);
	}
	if (node->e_total != 1)
	{
		ft_printf("Error\nLa carte doit contenir exactement 1 sortie (E)\n");
		free_elements(node);
	}
	if (node->c_total < 1)
	{
		ft_printf("Error\nLa carte doit contenir au moins 1 collectible (C)\n");
		free_elements(node);
	}
}

/*
* Vérifie les murs horizontaux (haut et bas de la carte)
*/
static void	check_horizontal_borders(t_map *node, int map_height, int map_width)
{
	int	i;

	i = 0;
	while (i < map_width)
	{
		if (node->map[0][i] != '1' || node->map[map_height - 1][i] != '1')
		{
			ft_printf("Error\nLa carte doit être entourée de murs\n");
			free_elements(node);
		}
		i++;
	}
}

/*
* Vérifie les murs verticaux (gauche et droite de la carte)
*/
static void	check_vertical_borders(t_map *node, int map_height, int map_width)
{
	int	i;

	i = 1;
	while (i < map_height)
	{
		if (node->map[i][0] != '1' || node->map[i][map_width - 1] != '1')
		{
			ft_printf("Error\nLa carte doit être entourée de murs\n");
			free_elements(node);
		}
		i++;
	}
}

/*
* Vérifie que la carte est entourée de murs (caractère '1')
*/
void	check_borders(t_map *node, int map_height, int map_width)
{
	check_horizontal_borders(node, map_height, map_width);
	check_vertical_borders(node, map_height, map_width);
}
