/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   check_errors.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: dibsejra <dibsejra@student.42lausanne.c    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/03/02 23:12:03 by dibsejra          #+#    #+#             */
/*   Updated: 2025/03/22 15:39:43 by dibsejra         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "so_long.h"

/*
* Vérifie que les arguments passés au programme sont valides :
* - Il doit y avoir exactement un argument
* - Le fichier doit être accessible
* - Le fichier doit avoir l'extension .ber
*/
void	arg_check(int argc, char **argv)
{
	int	fd;
	int	i;

	if (argc != 2)
	{
		ft_printf("Error\nUsage: %s <map_file>\n", argv[0]);
		exit(1);
	}
	fd = open(argv[1], O_RDONLY);
	if (fd < 0)
	{
		perror("Error\nCould not open file");
		exit(1);
	}
	i = 0;
	while (argv[1][i] && !(argv[1][i] == '.' && argv[1][i + 1] == 'b' &&
		argv[1][i + 2] == 'e' && argv[1][i + 3] == 'r'))
		i++;
	if (!argv[1][i])
	{
		ft_printf("Error\nFichier %s n'est pas un fichier .ber\n", argv[1]);
		exit(1);
	}
}

/*
* Vérifie que toutes les lignes de la carte ont la même longueur
* pour s'assurer que la carte est rectangulaire
*/
void	line_len_check(t_map *node)
{
	int		i;
	int		len;
	char	**temp;

	i = 0;
	temp = node->map;
	len = node->width;
	while (temp[i])
	{
		if (ft_mystrlen(temp[i]) == len)
			i++;
		else
		{
			ft_printf("Error\nCarte non rectangulaire - toutes les lignes doivent avoir la même longueur\n");
			free_elements(node);
		}
	}
}

/*
* Vérifie que la carte contient tous les éléments nécessaires :
* - Exactement un joueur (P)
* - Exactement une sortie (E)
* - Au moins un collectible (C)
* - Uniquement des caractères valides (0, 1, P, E, C)
*/
void	char_check(t_map *node)
{
	int	i;
	int	j;

	i = 0;
	node->p_total = 0;
	node->e_total = 0;
	node->c_total = 0;
	while (node->map[i])
	{
		j = 0;
		while (node->map[i][j] && valid_char(node, node->map[i][j]))
		{
			if (node->map[i][j] == 'P')
				node->p_total++;
			else if (node->map[i][j] == 'E')
			{
				store_exit(node, i, j);
				node->e_total++;
			}
			else if (node->map[i][j] == 'C')
				node->c_total++;
			j++;
		}
		i++;
	}
	check_pec(node);
}

/*
* Vérifie qu'il y a exactement un joueur, une sortie et au moins un collectible
*/
void	check_pec(t_map *node)
{
	if (node->p_total != 1)
	{
		ft_printf("Error\nLa carte doit contenir exactement 1 position de départ (P)\n");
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
* Vérifie que la carte est entourée de murs (caractère '1')
*/
void	check_borders(t_map *node, int map_height, int map_width)
{
	int	i;

	i = 0;
	while (i < map_width)
	{
		if (node->map[0][i] == '1' &&
				node->map[map_height - 1][i] == '1')
			i++;
		else
		{
			ft_printf("Error\nLa carte doit être entourée de murs\n");
			free_elements(node);
		}
	}
	i = 1;
	while (i < map_height)
	{
		if (node->map[i][0] == '1' &&
				node->map[i][map_width - 1] == '1')
			i++;
		else
		{
			ft_printf("Error\nLa carte doit être entourée de murs\n");
			free_elements(node);
		}
	}
}
