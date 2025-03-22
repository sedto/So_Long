/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   free.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: dibsejra <dibsejra@student.42lausanne.c    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/03/03 00:07:48 by dibsejra          #+#    #+#             */
/*   Updated: 2025/03/22 11:42:41 by dibsejra         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "so_long.h"

void	free_elements(t_map *node)
{
	if (!node)
		return ;
	if (node->map)
		free_map(node->map);
	if (node->visited)
		free_map(node->visited);
	if (node->map_str)
		free(node->map_str);
	if (node->exit)
		free(node->exit);
	if (node->start)
		free(node->start);
	free(node);
	exit(1);
}

void	free_map(char **map)
{
	int	i;

	i = 0;
	while (map[i])
	{
		free(map[i]);
		i++;
	}
	free(map);
}
