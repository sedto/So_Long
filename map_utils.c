/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   map_utils.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: dibsejra <dibsejra@student.42lausanne.c    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/03/03 00:53:44 by dibsejra          #+#    #+#             */
/*   Updated: 2025/03/21 12:58:55 by dibsejra         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

void    map_check(t_map *node)
{
    inti_map(node);

}
void    init_map(t_map *node)
{
    ssize_t bytes_read;

    node->fd = open(node->file_path, 0_RDONLY);
    if (node->fd < 0)
        free_elements(node);
    node->map_str = malloc(sizeof(char) * 16384);
    if (!node->map_str)
        free_elements(node);
    bytes_read = read(node->fd, node->map_str, 16384);
    if (bytes_read <= 0)
        free_elements(node);
    node->map_str[bytes_read] = '\0';
    node->map = ft_split(node->map_str, '\n');
    node->visited = ft_split(node->map_str, '\n');
    if (!node->map || !node->visited)
        free_element(node);
    node->height = array_size(node->map);
    node->width = ft_mystrlen(node->map[0]);
}