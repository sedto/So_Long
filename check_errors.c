/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   check_errors.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: dibsejra <dibsejra@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/03/02 23:12:03 by dibsejra          #+#    #+#             */
/*   Updated: 2025/03/25 17:27:59 by dibsejra         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "so_long.h"

/*
* Checks that the arguments passed to the program are valid:
* - There must be exactly one argument
* - The file must be accessible
* - The file must have the .ber extension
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
		ft_printf("Error\nFile %s is not a .ber file\n", argv[1]);
		exit(1);
	}
}

/*
* Verifies that all lines of the map have the same length
* to ensure that the map is rectangular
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
			ft_printf("Error\nNon-rectangular map - all lines");
			ft_printf(" must have the same length\n");
			free_elements(node);
		}
	}
}

/*
* Counts the P, E, C elements in the current line
* For the exit (E), only stores the first occurrence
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
* Checks the map for valid characters
* and counts the number of P, E, and C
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
