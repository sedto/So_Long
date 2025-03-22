/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   check_errors.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: dibsejra <dibsejra@student.42lausanne.c    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/03/02 23:12:03 by dibsejra          #+#    #+#             */
/*   Updated: 2025/03/22 10:40:16 by dibsejra         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "so_long.h"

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
		perror("Error\nCould not open file\n");
		exit(1);
	}
	i = 0;
	while (argv[1][i] && !(argv[1][i] == '.' && argv[1][i + 1] == 'b' &&
		argv[1][i + 2] == 'e' && argv[1][i + 3] == 'r'))
		i++;
	if (!argv[1][i])
	{
		ft_printf("Error\nFile %s is not a .ber file\n", argv[1]);
		exit(1);
	}
}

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
			free_elements(node);
	}
}

void	char_check(t_map *node)
{
	int	i;
	int	j;

	i = 0;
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

void	check_pec(t_map *node)
{
	if (node->p_total != 1)
		free_elements(node);
	if (node->e_total != 1)
		free_elements(node);
	if (node->c_total < 1)
		free_elements(node);
}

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
			free_elements(node);
	}
	i = 1;
	while (i < map_height)
	{
		if (node->map[i][0] == '1' &&
				node->map[i][map_width - 1] == '1')
			i++;
		else
			free_elements(node);
	}
}
