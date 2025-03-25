/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   init.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: dibsejra <dibsejra@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/03/21 17:46:10 by dibsejra          #+#    #+#             */
/*   Updated: 2025/03/25 17:27:51 by dibsejra         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "so_long.h"

/*
* Closes the game window and frees all allocated memory
*/
int	close_window(t_data *data)
{
	if (data->win)
		mlx_destroy_window(data->mlx, data->win);
	mlx_destroy_display(data->mlx);
	if (data->mlx)
		free(data->mlx);
	free_elements(data->node);
	return (0);
}

/*
* Key hook function that handles player movement
*/
int	key_hook(int keycode, t_data *var)
{
	if (keycode == ESC_KEY)
		close_window(var);
	else if (keycode == W_KEY)
	{
		move_up(var);
		ft_printf("move count: %d\n", var->node->move_count);
	}
	else if (keycode == A_KEY)
	{
		move_left(var);
		ft_printf("move count: %d\n", var->node->move_count);
	}
	else if (keycode == S_KEY)
	{
		move_down(var);
		ft_printf("move count: %d\n", var->node->move_count);
	}
	else if (keycode == D_KEY)
	{
		move_right(var);
		ft_printf("move count: %d\n", var->node->move_count);
	}
	return (0);
}

/*
* Initializes all data in the t_data struct
*/
void	init_data(t_data *var)
{
	var->mlx = NULL;
	var->win = NULL;
	var->img_ptr = NULL;
	var->wall_ptr = NULL;
	var->exit_ptr = NULL;
	var->bg_ptr = NULL;
	var->node = NULL;
}

/*
* Initializes the game window and renders the map in its initial stage
*/
int	init_game(t_map *node)
{
	t_data	var;

	node->move_count = 0;
	init_data(&var);
	var.mlx = mlx_init();
	if (!var.mlx)
		return (-1);
	var.node = node;
	var.win = mlx_new_window(var.mlx, node->width * 32,
			node->height * 32, "Farming Simulator");
	if (!var.win)
		return (-1);
	render_map(&var, node);
	mlx_hook(var.win, 17, 0, close_window, &var);
	mlx_key_hook(var.win, key_hook, &var);
	mlx_loop(var.mlx);
	return (0);
}
