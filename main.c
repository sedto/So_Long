/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: dibsejra <dibsejra@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/03/02 23:08:19 by dibsejra          #+#    #+#             */
/*   Updated: 2025/03/25 17:24:59 by dibsejra         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "so_long.h"

/*
* Initializes all fields of the t_map structure to NULL or 0
*/
void	init_node(t_map *node)
{
	node->file_path = NULL;
	node->map_str = NULL;
	node->map = NULL;
	node->visited = NULL;
	node->start = NULL;
	node->exit = NULL;
	node->player = NULL;
	node->c_total = 0;
	node->e_total = 0;
	node->c_bfs = 0;
	node->e_bfs = 0;
}

/*
* Main function: checks arguments, initializes the map,
* verifies map validity, and starts the game
*/
int	main(int argc, char **argv)
{
	t_map	*node;

	node = NULL;
	arg_check(argc, argv);
	node = malloc(sizeof(t_map));
	if (!node)
		exit(1);
	init_node(node);
	node->file_path = argv[1];
	map_check(node);
	if (init_game(node) == -1)
		free_elements(node);
	return (0);
}
