/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   map_utils_init.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: dibsejra <dibsejra@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/03/22 15:50:10 by dibsejra          #+#    #+#             */
/*   Updated: 2025/03/25 17:28:09 by dibsejra         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "so_long.h"

/*
* Opens the map file and checks if it can be read
*/
static int	open_map_file(t_map *node)
{
	node->fd = open(node->file_path, O_RDONLY);
	if (node->fd < 0)
	{
		ft_printf("Error\nFailed to open map file\n");
		free_elements(node);
	}
	return (1);
}

/*
* Allocates memory to store the file contents
*/
static int	allocate_map_memory(t_map *node)
{
	node->map_str = malloc(sizeof(char) * 16384);
	if (!node->map_str)
	{
		ft_printf("Error\nMemory allocation failed\n");
		free_elements(node);
	}
	return (1);
}

/*
* Reads the file content and verifies that it's not empty
*/
static int	read_map_file(t_map *node)
{
	ssize_t	bytes_read;

	bytes_read = read(node->fd, node->map_str, 16384);
	if (bytes_read <= 0)
	{
		ft_printf("Error\nEmpty map file or reading error\n");
		free_elements(node);
	}
	node->map_str[bytes_read] = '\0';
	return (bytes_read);
}

/*
* Processes the file content to create the map and visited arrays
*/
static void	process_map_data(t_map *node)
{
	node->map = ft_split(node->map_str, '\n');
	node->visited = ft_split(node->map_str, '\n');
	if (!node->map || !node->visited)
	{
		ft_printf("Error\nFailed while processing the map\n");
		free_elements(node);
	}
}

/*
* Initializes the map from the file
* Reads the file content and stores it in map_str
* Splits map_str into lines to create the 2D map
* Determines the height and width of the map
*/
void	init_map(t_map *node)
{
	open_map_file(node);
	allocate_map_memory(node);
	read_map_file(node);
	process_map_data(node);
	node->height = array_size(node->map);
	if (node->height > 100 || !node->map[0])
	{
		ft_printf("Error\nMap too large or invalid format\n");
		free_elements(node);
	}
	node->width = ft_mystrlen(node->map[0]);
	if (node->width > 100)
	{
		ft_printf("Error\nMap too wide (max 100 characters)\n");
		free_elements(node);
	}
}
