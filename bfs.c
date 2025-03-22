/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   bfs.c                                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: dibsejra <dibsejra@student.42lausanne.c    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/03/21 18:04:36 by dibsejra          #+#    #+#             */
/*   Updated: 2025/03/22 15:38:56 by dibsejra         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "so_long.h"

/*
* Structure pour représenter une position dans la file
*/
typedef struct s_queue_node
{
	int	y;
	int	x;
}	t_queue_node;

/*
* Version itérative de BFS qui utilise une file pour explorer tous les chemins
* accessibles depuis la position de départ.
*/
void	bfs(char **visited, t_map *node, t_pos start)
{
	t_queue_node	*queue;
	int				front;
	int				rear;
	int				new_y;
	int				new_x;
	int				i;
	int				dy[4] = {-1, 1, 0, 0}; // Directions: haut, bas, gauche, droite
	int				dx[4] = {0, 0, -1, 1};

	// Allocation de la file avec une taille maximale basée sur les dimensions de la carte
	queue = malloc(sizeof(t_queue_node) * (node->height * node->width));
	if (!queue)
	{
		ft_printf("Error\nÉchec d'allocation mémoire pour BFS\n");
		free_elements(node);
		exit(1);
	}
	
	// Initialisation de la file
	front = 0;
	rear = 0;
	
	// Ajouter la position de départ à la file
	queue[rear].y = start.y;
	queue[rear].x = start.x;
	rear++;
	visited[start.y][start.x] = 'v';
	
	// Tant que la file n'est pas vide
	while (front < rear)
	{
		// Position actuelle = premier élément de la file
		new_y = queue[front].y;
		new_x = queue[front].x;
		front++;
		
		// Vérifier si on a trouvé un collectible ou la sortie
		if (node->map[new_y][new_x] == 'C')
			node->c_bfs++;
		if (node->map[new_y][new_x] == 'E')
			node->e_bfs++;
		
		// Explorer les 4 directions
		i = 0;
		while (i < 4)
		{
			// Calcul de la nouvelle position
			int next_y = new_y + dy[i];
			int next_x = new_x + dx[i];
			
			// Vérifier si la nouvelle position est valide
			if (next_y >= 0 && next_y < node->height && 
				next_x >= 0 && next_x < node->width)
			{
				// Si pas encore visitée et pas un mur
				if (visited[next_y][next_x] != 'v' && visited[next_y][next_x] != '1')
				{
					// Marquer comme visitée
					visited[next_y][next_x] = 'v';
					
					// Ajouter à la file
					queue[rear].y = next_y;
					queue[rear].x = next_x;
					rear++;
				}
			}
			i++;
		}
	}
	
	// Libérer la file
	free(queue);
}

/*
Checks if a position is within the boundaries of the map
then checks if the current position is a wall or has already been visited
returns 1 if valid position and 0 if not
*/
int	valid_pos(int row, int column, t_map *node, char **map_copy)
{
	int		valid;
	char	current;

	valid = 0;
	current = map_copy[row][column];
	if (row >= 0 && row < node->height && column >= 0 && column < node->width)
		valid = 1;
	if (current == '1' || current == 'v')
		valid = 0;
	if (valid)
		return (1);
	else
		return (0);
}
