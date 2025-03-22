/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   map_utils_init.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: dibsejra <dibsejra@student.42lausanne.c    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/03/22 15:50:10 by dibsejra          #+#    #+#             */
/*   Updated: 2025/03/22 16:12:44 by dibsejra         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "so_long.h"

/*
* Ouvre le fichier de carte et vérifie qu'il peut être lu
*/
static int	open_map_file(t_map *node)
{
	node->fd = open(node->file_path, O_RDONLY);
	if (node->fd < 0)
	{
		ft_printf("Error\nImpossible d'ouvrir le fichier de carte\n");
		free_elements(node);
	}
	return (1);
}

/*
* Alloue la mémoire pour stocker le contenu du fichier
*/
static int	allocate_map_memory(t_map *node)
{
	node->map_str = malloc(sizeof(char) * 16384);
	if (!node->map_str)
	{
		ft_printf("Error\nÉchec d'allocation mémoire\n");
		free_elements(node);
	}
	return (1);
}

/*
* Lit le contenu du fichier et vérifie qu'il n'est pas vide
*/
static int	read_map_file(t_map *node)
{
	ssize_t	bytes_read;

	bytes_read = read(node->fd, node->map_str, 16384);
	if (bytes_read <= 0)
	{
		ft_printf("Error\nFichier de carte vide ou erreur de lecture\n");
		free_elements(node);
	}
	node->map_str[bytes_read] = '\0';
	return (bytes_read);
}

/*
* Traite le contenu du fichier pour créer les tableaux map et visited
*/
static void	process_map_data(t_map *node)
{
	node->map = ft_split(node->map_str, '\n');
	node->visited = ft_split(node->map_str, '\n');
	if (!node->map || !node->visited)
	{
		ft_printf("Error\nÉchec lors du traitement de la carte\n");
		free_elements(node);
	}
}

/*
* Initialise la carte à partir du fichier
* Lit le contenu du fichier et le stocke dans map_str
* Divise map_str en lignes pour créer la carte 2D
* Détermine la hauteur et la largeur de la carte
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
		ft_printf("Error\nCarte trop grande ou format invalide\n");
		free_elements(node);
	}
	node->width = ft_mystrlen(node->map[0]);
	if (node->width > 100)
	{
		ft_printf("Error\nCarte trop large (max 100 caractères)\n");
		free_elements(node);
	}
}
