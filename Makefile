# **************************************************************************** #
#                                                                              #
#                                                         :::      ::::::::    #
#    Makefile                                           :+:      :+:    :+:    #
#                                                     +:+ +:+         +:+      #
#    By: dibsejra <dibsejra@student.42lausanne.c    +#+  +:+       +#+         #
#                                                 +#+#+#+#+#+   +#+            #
#    Created: 2025/03/22 10:00:00 by dibsejra          #+#    #+#              #
#    Updated: 2025/03/22 16:56:20 by dibsejra         ###   ########.fr        #
#                                                                              #
# **************************************************************************** #

NAME = so_long

# Compilateur et flags
CC = cc
CFLAGS = -Wall -Wextra -Werror
RM = rm -f

# Chemins des bibliothèques
MLX_DIR = mlx
LIBFT_DIR = libft
GNL_DIR = GNL
PRINTF_DIR = printf

# Fichiers sources
SRCS = main.c \
       utils.c \
       init.c \
       render.c \
       draw.c \
       movement.c \
       bfs.c \
       check_errors.c \
       map_utils.c \
       free.c \
       ft_utils.c \
       render_map.c \
       render_xpm.c \
       render_xpm_to_image.c \
       draw_image.c \
       bfs_utils.c \
       check_errors_utils.c \
       map_utils_init.c \
       map_utils_extra.c

# Fichiers objets
OBJS = $(SRCS:.c=.o)

# Headers et bibliothèques
INCLUDES = -I. -I$(MLX_DIR) -I$(LIBFT_DIR) -I$(PRINTF_DIR)
LIBS = -L$(MLX_DIR) -lmlx -L$(LIBFT_DIR) -lft -L$(PRINTF_DIR) -lftprintf -lXext -lX11 -lm

# Fichiers GNL à compiler directement
GNL_SRCS = $(GNL_DIR)/get_next_line.c $(GNL_DIR)/get_next_line_utils.c
GNL_OBJS = $(GNL_SRCS:.c=.o)

# Règles
all: $(NAME)

# Compilation des bibliothèques
libs:
	@make -C $(MLX_DIR)
	@make -C $(LIBFT_DIR)
	@make -C $(PRINTF_DIR)

# Compilation du programme principal
$(NAME): libs $(OBJS) $(GNL_OBJS)
	$(CC) $(CFLAGS) $(OBJS) $(GNL_OBJS) $(LIBS) -o $(NAME)

%.o: %.c
	$(CC) $(CFLAGS) $(INCLUDES) -c $< -o $@

clean:
	$(RM) $(OBJS) $(GNL_OBJS)
	@make -C $(MLX_DIR) clean
	@make -C $(LIBFT_DIR) clean
	@make -C $(PRINTF_DIR) clean

fclean: clean
	$(RM) $(NAME)
	@make -C $(LIBFT_DIR) fclean
	@make -C $(PRINTF_DIR) fclean

re: fclean all

.PHONY: all clean fclean re libs