/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   utils.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: dibsejra <dibsejra@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/03/21 17:41:36 by dibsejra          #+#    #+#             */
/*   Updated: 2025/03/21 17:42:05 by dibsejra         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "so_long.h"

int	array_size(char **array)
{
	int	size;

	size = 0;
	while (array[size])
		size++;
	return (size);
}

int	ft_mystrlen(char *str)
{
	int	len;

	len = 0;
	while (str[len] != '\0')
		len++;
	return (len);
}


int	valid_char(t_map *node, char c)
{
	if (c == '0' || c == '1' || c == 'C' || c == 'E' || c == 'P')
		return (1);
	else
		free_elements(node);
	return (0);
}

void	store_exit(t_map *node, int i, int j)
{
	t_pos	*exit;

	exit = malloc(sizeof(t_pos));
	if (!exit)
		free_elements(node);
	exit->y = i;
	exit->x = j;
	node->exit = exit;
}
