# **************************************************************************** #
#                                                                              #
#                                                         :::      ::::::::    #
#    Makefile                                           :+:      :+:    :+:    #
#                                                     +:+ +:+         +:+      #
#    By: emarcell <emarcell@student.42.fr>          +#+  +:+       +#+         #
#                                                 +#+#+#+#+#+   +#+            #
#    Created: 2025/11/07 15:37:33 by emarcell          #+#    #+#              #
#    Updated: 2026/12/22 01:39:57 by emarcell         ###   ########.fr        #
#                                                                              #
# **************************************************************************** #

# COMPILER & FLAGS
CC      := gcc
CFLAGS  := -Wall -Wextra -Werror -g -O0

# DIRECTORIES
SRCDIR  	:= ./src
INCDIR  	:= ./inc
MLX42DIR	:= ./MLX42

# SOURCES & OUTPUT
NAME    := piano-man
SRC     := $(addprefix $(SRCDIR)/,	main.c)

OBJ     := $(SRC:.c=.o)

# LIBRARIES
MLX42	:= $(MLX42DIR)/build/libmlx42.a
LDLIBS	:= -ldl -lglfw -pthread -lm
LIBS	:= $(MLX42) $(LDLIBS)

# INCLUDE DIRS (your project and ibraries)
INCLUDES := -I$(INCDIR) -I$(MLX42DIR)/include # -lXext -lX11

# PHONY
.PHONY: all clean fclean re

# ALL
all: $(NAME)

# LINKING
$(NAME): $(OBJ) $(LIBS)
	$(CC) $(CFLAGS) $(OBJ) $(LIBS) -o $@ $(INCLUDES)

# Compile .o from .c
%.o: %.c
	$(CC) $(CFLAGS) -c $< -o $@ $(INCLUDES)

# MAKE DEPENDENT LIBRARIES
$(LIBS):
	cmake -S $(MLX42DIR) -B $(MLX42DIR)/build
	cmake --build $(MLX42DIR)/build -j4

clean:
	rm -f $(OBJ)

fclean: clean
	rm -f $(NAME)

re: fclean
	$(MAKE) all
