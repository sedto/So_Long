/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   utils.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: dibsejra <dibsejra@student.42lausanne.c    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/03/21 17:41:36 by dibsejra          #+#    #+#             */
/*   Updated: 2025/03/26 11:36:40 by dibsejra         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "so_long.h"

/*
* Calculates the size of a string array
* by counting the number of elements until NULL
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
* Calculates the length of a string
* by counting the number of characters until '\0'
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
* Checks if a character is valid for the map
* Only characters 0, 1, C, E and P are allowed
*/
int	valid_char(t_map *node, char c)
{
	if (c == '0' || c == '1' || c == 'C' || c == 'E' || c == 'P')
		return (1);
	else
	{
		ft_printf("Error\nInvalid character in map: '%c'.", c);
		ft_printf(" Only 0, 1, C, E and P are allowed\n");
		free_elements(node);
	}
	return (0);
}

/*
* Stores the exit coordinates in the t_map structure
* Frees any previously stored exit to avoid memory leaks
*/
void	store_exit(t_map *node, int i, int j)
{
	t_pos	*exit;

	if (node->exit != NULL)
		free(node->exit);
	exit = malloc(sizeof(t_pos));
	if (!exit)
	{
		ft_printf("Error\nMemory allocation failed\n");
		free_elements(node);
	}
	exit->y = i;
	exit->x = j;
	node->exit = exit;
}
