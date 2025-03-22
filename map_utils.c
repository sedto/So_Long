/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   map_utils.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: dibsejra <dibsejra@student.42lausanne.c    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/03/03 00:53:44 by dibsejra          #+#    #+#             */
/*   Updated: 2025/03/22 15:39:07 by dibsejra         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "so_long.h"

/*
* Vérifie si la carte est valide en effectuant plusieurs vérifications :
* - La carte est rectangulaire
* - Il y a un joueur, une sortie et au moins un collectible
* - Les bords de la carte sont fermés (entourés de murs)
* - Il existe un chemin valide pour atteindre tous les collectibles et la sortie
*/
void    map_check(t_map *node)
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
      ft_printf("Error\nChemin impossible vers tous les collectibles ou la sortie\n");
      free_elements(node);
   }
   node->map[node->exit->y][node->exit->x] = 'E';
}

/*
* Initialise la carte à partir du fichier
* Lit le contenu du fichier et le stocke dans map_str
* Divise map_str en lignes pour créer la carte 2D
* Détermine la hauteur et la largeur de la carte
*/
void    init_map(t_map *node)
{
   ssize_t bytes_read;

   node->fd = open(node->file_path, O_RDONLY);
   if (node->fd < 0)
   {
       ft_printf("Error\nImpossible d'ouvrir le fichier de carte\n");
       free_elements(node);
   }
   node->map_str = malloc(sizeof(char) * 16384);
   if (!node->map_str)
   {
       ft_printf("Error\nÉchec d'allocation mémoire\n");
       free_elements(node);
   }
   bytes_read = read(node->fd, node->map_str, 16384);
   if (bytes_read <= 0)
   {
       ft_printf("Error\nFichier de carte vide ou erreur de lecture\n");
       free_elements(node);
   }
   node->map_str[bytes_read] = '\0';
   node->map = ft_split(node->map_str, '\n');
   node->visited = ft_split(node->map_str, '\n');
   if (!node->map || !node->visited)
   {
       ft_printf("Error\nÉchec lors du traitement de la carte\n");
       free_elements(node);
   }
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

/*
* Compte le nombre de lignes dans un fichier
*/
int count_lines(int *fd, char *map_path)
{
   int		count;
   char	buf[BUFFER_SIZE];
   ssize_t	bytes_read;
   int		i;

   count = 0;
   bytes_read = read(*fd, buf, BUFFER_SIZE);
   if (bytes_read <= 0)
   	return (-2);
   while (bytes_read > 0)
   {
   	i = 0;
   	while (i < bytes_read)
   	{
   		if (buf[i] == '\n')
   			count++;
   		i++;
   	}
   	bytes_read = read(*fd, buf, BUFFER_SIZE);
   }
   close(*fd);
   *fd = open(map_path, O_RDONLY);
   return (count);
}

/*
* Trouve la position de départ du joueur sur la carte
*/
void	find_start(char **map, t_map *node)
{
   int		i;
   int		j;
   t_pos	*start;

   start = malloc(sizeof(t_pos));
   if (!start)
   {
      ft_printf("Error\nÉchec d'allocation mémoire\n");
      free_elements(node);
   }
   i = 0;
   while (map[i])
   {
   	j = 0;
   	while (map[i][j])
   	{
   		if (map[i][j] == 'P')
   		{
   			start->y = i;
   			start->x = j;
   		}
   		j++;
   	}
   	i++;
   }
   node->start = start;
}
