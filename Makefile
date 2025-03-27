# **************************************************************************** #
#                                                                              #
#                                                         :::      ::::::::    #
#    Makefile                                           :+:      :+:    :+:    #
#                                                     +:+ +:+         +:+      #
#    By: dibsejra <dibsejra@student.42.fr>          +#+  +:+       +#+         #
#                                                 +#+#+#+#+#+   +#+            #
#    Created: 2025/03/27 14:14:22 by dibsejra          #+#    #+#              #
#    Updated: 2025/03/27 14:14:24 by dibsejra         ###   ########.fr        #
#                                                                              #
# **************************************************************************** #


NAME        = so_long

# Compilateur et flags
CC          = cc
CFLAGS      = -Wall -Wextra -Werror
RM          = rm -f

# Chemins des bibliothèques
MLX_DIR     = mlx
LIBFT_DIR   = libft
GNL_DIR     = GNL
PRINTF_DIR  = printf

# Dossier pour les objets
OBJ_DIR     = obj

# Codes couleur
GREEN       = \033[32m
RED         = \033[31m
YELLOW      = \033[33m
BLUE        = \033[34m
RESET       = \033[0m

# Fichiers sources
SRCS        = main.c \
              utils.c \
              init.c \
              render.c \
              movement.c \
              movement_utils.c \
              bfs.c \
              check_errors.c \
              map_utils.c \
              free.c \
              sprites.c \
              bfs_utils.c \
              check_errors_utils.c \
              map_utils_init.c \
              map_utils_extra.c

# Fichiers headers
HEADERS     = so_long.h

# Fichiers objets
OBJS        = $(patsubst %.c,$(OBJ_DIR)/%.o,$(SRCS))

# Headers et bibliothèques
INCLUDES    = -I. -I$(MLX_DIR) -I$(LIBFT_DIR) -I$(PRINTF_DIR) -I$(GNL_DIR)
LIBS        = -L$(MLX_DIR) -lmlx -L$(LIBFT_DIR) -lft -L$(PRINTF_DIR) -lftprintf -L$(GNL_DIR) -lgnl -lXext -lX11 -lm

# Bibliothèques statiques
MLX_LIB     = $(MLX_DIR)/libmlx.a
LIBFT_LIB   = $(LIBFT_DIR)/libft.a
PRINTF_LIB  = $(PRINTF_DIR)/libftprintf.a
GNL_LIB     = $(GNL_DIR)/libgnl.a

# Règles
all: $(OBJ_DIR) $(NAME)

# Création du dossier obj
$(OBJ_DIR):
	@mkdir -p $(OBJ_DIR)

# Bibliothèques avec vérification de dates
$(MLX_LIB):
	@printf "$(BLUE)[Compilation de MLX...]$(RESET)\n"
	@make -sC $(MLX_DIR)

$(LIBFT_LIB):
	@printf "$(BLUE)[Compilation de LIBFT...]$(RESET)\n"
	@make -sC $(LIBFT_DIR)

$(PRINTF_LIB):
	@printf "$(BLUE)[Compilation de PRINTF...]$(RESET)\n"
	@make -sC $(PRINTF_DIR)

$(GNL_LIB):
	@printf "$(BLUE)[Compilation de GNL...]$(RESET)\n"
	@make -sC $(GNL_DIR)

# Règle de compilation pour les objets
$(OBJ_DIR)/%.o: %.c $(HEADERS) | $(OBJ_DIR)
	@$(CC) $(CFLAGS) $(INCLUDES) -c $< -o $@
	@printf "$(GREEN)Compilation: $<$(RESET)\n"

# Compilation du programme principal
$(NAME): $(OBJS) $(MLX_LIB) $(LIBFT_LIB) $(PRINTF_LIB) $(GNL_LIB)
	@printf "$(YELLOW)[Édition des liens...]$(RESET)\n"
	@$(CC) $(CFLAGS) $(OBJS) $(LIBS) -o $(NAME)
	@printf "$(GREEN)[Programme $(NAME) créé avec succès]$(RESET)\n"

clean:
	@printf "$(RED)[Suppression des objets]$(RESET)\n"
	@$(RM) -r $(OBJ_DIR)
	@make -sC $(MLX_DIR) clean
	@make -sC $(LIBFT_DIR) clean
	@make -sC $(PRINTF_DIR) clean
	@make -sC $(GNL_DIR) clean

fclean: clean
	@printf "$(RED)[Suppression de $(NAME)]$(RESET)\n"
	@$(RM) $(NAME)
	@make -sC $(LIBFT_DIR) fclean
	@make -sC $(PRINTF_DIR) fclean
	@make -sC $(GNL_DIR) fclean
	@printf "$(RED)[Tout a été nettoyé]$(RESET)\n"

re: fclean all

.PHONY: all clean fclean re