/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   check_errors.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: dibsejra <dibsejra@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/03/02 23:12:03 by dibsejra          #+#    #+#             */
/*   Updated: 2025/03/25 16:02:35 by dibsejra         ###   ########.fr       */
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
			ft_printf("Error\nCarte non rectangulaire - toutes les lignes");
			ft_printf(" doivent avoir la même longueur\n");
			free_elements(node);
		}
	}
}

/*
* Compte les éléments P, E, C dans la ligne courante
* Pour l'exit (E), ne stocke que la première occurence
*/
static void	count_elements(t_map *node, int i, int j)
{
	if (node->map[i][j] == 'P')
		node->p_total++;
	else if (node->map[i][j] == 'E')
	{
		if (node->e_total == 0)
			store_exit(node, i, j);
		node->e_total++;
	}
	else if (node->map[i][j] == 'C')
		node->c_total++;
}

/*
* Vérifie la carte pour les caractères valides
* et compte le nombre de P, E et C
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
			count_elements(node, i, j);
			j++;
		}
		i++;
	}
	check_pec(node);
}
