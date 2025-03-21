/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: dibsejra <dibsejra@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/03/02 23:08:19 by dibsejra          #+#    #+#             */
/*   Updated: 2025/03/21 16:10:38 by dibsejra         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "so_long.h"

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

int main(int argc, char **argv)
{
	t_map   *node;

    node = NULL;
    arg_check(argc, argv);
    node = malloc(sizeof (t_map));
    if (!node)
        free_elements(node);
    init_node(node); // Reprendre depuis ici 
    node->file_path = argv[1];
    map_check(node);
	return(0);
}