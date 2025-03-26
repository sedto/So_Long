/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   sprites.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: dibsejra <dibsejra@student.42lausanne.c    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/03/25 18:15:10 by dibsejra          #+#    #+#             */
/*   Updated: 2025/03/26 14:24:58 by dibsejra         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "so_long.h"

/*
* Initializes the sprites structure
*/
static t_sprites	*init_sprites(void)
{
	t_sprites	*sprites;

	sprites = malloc(sizeof(t_sprites));
	if (!sprites)
		return (NULL);
	sprites->player = NULL;
	sprites->wall = NULL;
	sprites->bg = NULL;
	sprites->collectible = NULL;
	sprites->exit = NULL;
	sprites->img_width = 32;
	sprites->img_height = 32;
	return (sprites);
}

/*
* Frees all allocated sprite resources
*/
void	free_sprites(t_data *var)
{
	if (!var->sprites)
		return ;
	if (var->sprites->player)
		mlx_destroy_image(var->mlx, var->sprites->player);
	if (var->sprites->wall)
		mlx_destroy_image(var->mlx, var->sprites->wall);
	if (var->sprites->bg)
		mlx_destroy_image(var->mlx, var->sprites->bg);
	if (var->sprites->collectible)
		mlx_destroy_image(var->mlx, var->sprites->collectible);
	if (var->sprites->exit)
		mlx_destroy_image(var->mlx, var->sprites->exit);
	free(var->sprites);
}

/*
* Loads player and wall sprites
*/
static int	load_player_wall(t_data *var)
{
	var->sprites = init_sprites();
	if (!var->sprites)
		return (ft_printf("Error\nFailed to allocate memory for sprites\n"), 0);
	var->sprites->player = mlx_xpm_file_to_image(var->mlx, PLAYERPATH,
			&var->sprites->img_width, &var->sprites->img_height);
	if (!var->sprites->player)
		return (free_sprites(var),
			ft_printf("Error\nFailed to load player sprite\n"), 0);
	var->sprites->wall = mlx_xpm_file_to_image(var->mlx, WALLPATH,
			&var->sprites->img_width, &var->sprites->img_height);
	if (!var->sprites->wall)
		return (free_sprites(var),
			ft_printf("Error\nFailed to load wall sprite\n"), 0);
	return (1);
}

/*
* Loads background, collectible and exit sprites
*/
static int	load_bg_collectible_exit(t_data *var)
{
	var->sprites->bg = mlx_xpm_file_to_image(var->mlx, BGPATH,
			&var->sprites->img_width, &var->sprites->img_height);
	if (!var->sprites->bg)
		return (free_sprites(var),
			ft_printf("Error\nFailed to load background sprite\n"), 0);
	var->sprites->collectible = mlx_xpm_file_to_image(var->mlx, OBJPATH,
			&var->sprites->img_width, &var->sprites->img_height);
	if (!var->sprites->collectible)
		return (free_sprites(var),
			ft_printf("Error\nFailed to load collectible sprite\n"), 0);
	var->sprites->exit = mlx_xpm_file_to_image(var->mlx, EXITPATH,
			&var->sprites->img_width, &var->sprites->img_height);
	if (!var->sprites->exit)
		return (free_sprites(var),
			ft_printf("Error\nFailed to load exit sprite\n"), 0);
	return (1);
}

/*
* Loads all game sprites at once
*/
int	load_sprites(t_data *var)
{
	if (!load_player_wall(var))
		return (0);
	if (!load_bg_collectible_exit(var))
		return (0);
	return (1);
}
