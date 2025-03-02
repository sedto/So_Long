/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   check_errors.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: dibsejra <dibsejra@student.42lausanne.c    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/03/02 23:12:03 by dibsejra          #+#    #+#             */
/*   Updated: 2025/03/02 23:55:06 by dibsejra         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "so_long.h"

void    arg_check(int argc, char **argv)
{
    int	fd;
	int	i;

	if (argc != 2)
	{
		ft_printf("Error \n Usage: %s <map_file>", argv[0]);
		exit (1);
	}
	fd = open(argv[1], 0_RDONLY)
	if (fd < 0)
	{
		perror("Error\nCould not open file\n");
		exit(1);
	}
	len = ft_strlen(argv[1]);
	if (len < 4 || strcmp(argv[1] + len - 4, ".ber") != 0) 
	{
    	ft_printf("Error\nFile %s is not a .ber file\n", argv[1]);
    	exit(1);
	}

}