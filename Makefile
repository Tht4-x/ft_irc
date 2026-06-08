# **************************************************************************** #
#                                                                              #
#                                                         :::      ::::::::    #
#    Makefile                                           :+:      :+:    :+:    #
#                                                     +:+ +:+         +:+      #
#    By: mrakipaj <mrakipaj@student.42.fr>          +#+  +:+       +#+         #
#                                                 +#+#+#+#+#+   +#+            #
#    Created: 2026/05/18 15:23:08 by dancel            #+#    #+#              #
#    Updated: 2026/06/02 18:32:17 by mrakipaj         ###   ########.fr        #
#                                                                              #
# **************************************************************************** #


# Variables de Compilation
# ============================
NAME             = ircserv
CC               = c++
CFLAGS           = -Wall -Werror -Wextra -g3 -std=c++98# -fsanitize=address

# Fichiers source
# ============================
SRC_FILES   = $(wildcard sources/*.cpp) $(wildcard sources/commands/*.cpp)
OBJ_FILES   = $(patsubst sources/%.cpp,objects/%.o,\
            $(patsubst sources/commands/%.cpp,objects/%.o,$(SRC_FILES)))
INCLUDES	= -I ./includes

# Cible principale
# ============================
all: create_objects_dirs $(NAME)

$(NAME): $(OBJ_FILES)
	$(CC) $(CFLAGS) $(INCLUDES) $^ -o $@

create_objects_dirs: objects

objects:
	mkdir -p objects

objects/%.o: sources/%.cpp
	$(CC) $(CFLAGS) $(INCLUDES) -c $< -o $@

objects/%.o: sources/commands/%.cpp
	$(CC) $(CFLAGS) $(INCLUDES) -c $< -o $@

# Nettoyage des fichiers
# ============================
clean:
	@rm -rf objects

fclean: clean
	@rm -f ircserv

# Rebuild
# ============================
re: fclean all

# Cibles "fantômes"
# ============================
.PHONY: all clean fclean re bonus
