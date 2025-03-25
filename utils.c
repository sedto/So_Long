/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   utils.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: dibsejra <dibsejra@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/03/21 17:41:36 by dibsejra          #+#    #+#             */
/*   Updated: 2025/03/25 16:21:20 by dibsejra         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "so_long.h"

/*
* Calcule la taille d'un tableau de chaînes de caractères

* en comptant le nombre d'éléments jusqu'à NULL
*/
int	array_size(char **array)
{
	int	size;

	size = 0;
	while (array[size])
		size++;
	return (size);
}

/*
* Calcule la longueur d'une chaîne de caractères
* en comptant le nombre de caractères jusqu'à '\0'
*/
int	ft_mystrlen(char *str)
{
	int	len;

	len = 0;
	while (str[len] != '\0')
		len++;
	return (len);
}

/*
* Vérifie si un caractère est valide pour la carte
* Seuls les caractères 0, 1, C, E et P sont autorisés
*/
int	valid_char(t_map *node, char c)
{
	if (c == '0' || c == '1' || c == 'C' || c == 'E' || c == 'P')
		return (1);
	else
	{
		ft_printf("Error\nCaractère invalide dans la carte: '%c'.", c);
		ft_printf(" Seuls 0, 1, C, E et P sont autorisés\n");
		free_elements(node);
	}
	return (0);
}

/*
* Stocke les coordonnées de la sortie dans la structure t_map
* Libère toute sortie précédemment stockée pour éviter les fuites
*/
void	store_exit(t_map *node, int i, int j)
{
	t_pos	*exit;

	if (node->exit != NULL)
		free(node->exit);
	exit = malloc(sizeof(t_pos));
	if (!exit)
	{
		ft_printf("Error\nÉchec d'allocation mémoire\n");
		free_elements(node);
	}
	exit->y = i;
	exit->x = j;
	node->exit = exit;
}
