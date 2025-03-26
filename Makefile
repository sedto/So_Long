# **************************************************************************** #
#                                                                              #
#                                                         :::      ::::::::    #
#    Makefile                                           :+:      :+:    :+:    #
#                                                     +:+ +:+         +:+      #
#    By: dibsejra <dibsejra@student.42lausanne.c    +#+  +:+       +#+         #
#                                                 +#+#+#+#+#+   +#+            #
#    Created: 2025/03/22 10:00:00 by dibsejra          #+#    #+#              #
#    Updated: 2025/03/26 14:49:44 by dibsejra         ###   ########.fr        #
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
BUILD_FLAG  = $(OBJ_DIR)/.build_flag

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
              render_map.c \
			  sprites.c \
              bfs_utils.c \
              check_errors_utils.c \
              map_utils_init.c \
              map_utils_extra.c

# Fichiers headers
HEADERS     = so_long.h

# Fichiers objets
OBJS        = $(addprefix $(OBJ_DIR)/, $(SRCS:.c=.o))

# Headers et bibliothèques
INCLUDES    = -I. -I$(MLX_DIR) -I$(LIBFT_DIR) -I$(PRINTF_DIR) -I$(GNL_DIR)
LIBS        = -L$(MLX_DIR) -lmlx -L$(LIBFT_DIR) -lft -L$(PRINTF_DIR) -lftprintf -L$(GNL_DIR) -lgnl -lXext -lX11 -lm

# Bibliothèques statiques
MLX_LIB     = $(MLX_DIR)/libmlx.a
LIBFT_LIB   = $(LIBFT_DIR)/libft.a
PRINTF_LIB  = $(PRINTF_DIR)/libftprintf.a
GNL_LIB     = $(GNL_DIR)/libgnl.a

# Règles
all: $(NAME)

# Création du dossier obj
$(OBJ_DIR):
	@mkdir -p $(OBJ_DIR)

# Compilation des bibliothèques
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

.PHONY: libs
libs: $(MLX_LIB) $(LIBFT_LIB) $(PRINTF_LIB) $(GNL_LIB)
	@printf "$(GREEN)[Bibliothèques compilées avec succès]$(RESET)\n"

# Utilisation d'un fichier témoin pour éviter la recompilation
$(BUILD_FLAG): $(OBJS) $(MLX_LIB) $(LIBFT_LIB) $(PRINTF_LIB) $(GNL_LIB)
	@printf "\n$(YELLOW)[Édition des liens...]$(RESET)\n"
	@$(CC) $(CFLAGS) $(OBJS) $(LIBS) -o $(NAME)
	@printf "$(GREEN)[Programme $(NAME) créé avec succès]$(RESET)\n"
	@touch $(BUILD_FLAG)

# Compilation du programme principal
$(NAME): $(OBJ_DIR) $(BUILD_FLAG)
	@if [ -f $(NAME) ]; then \
		printf "$(GREEN)[$(NAME) est déjà à jour]$(RESET)\n"; \
	fi

# Règle pour les fichiers sources normaux
$(OBJ_DIR)/%.o: %.c $(HEADERS) | $(OBJ_DIR)
	@$(CC) $(CFLAGS) $(INCLUDES) -c $< -o $@
	@printf "\r$(GREEN)Compilation en cours : %-50s$(RESET)" "$<"

clean:
	@printf "$(RED)[Suppression du dossier obj]$(RESET)\n"
	@rm -rf $(OBJ_DIR)
	@make -sC $(MLX_DIR) clean
	@make -sC $(LIBFT_DIR) clean
	@make -sC $(PRINTF_DIR) clean
	@make -sC $(GNL_DIR) clean
	@printf "$(RED)[Objets supprimés]$(RESET)\n"

fclean: clean
	@printf "$(RED)[Suppression de $(NAME)]$(RESET)\n"
	@rm -f $(NAME)
	@make -sC $(LIBFT_DIR) fclean
	@make -sC $(PRINTF_DIR) fclean
	@make -sC $(GNL_DIR) fclean
	@printf "$(RED)[Tout a été nettoyé]$(RESET)\n"

re: fclean all

.PHONY: all clean fclean re libs