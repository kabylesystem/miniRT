NAME		= miniRT
CC			= cc
CFLAGS		= -Wall -Wextra -Werror -std=c17
MLX_DIR		= minilibx-linux
MLX			= $(MLX_DIR)/libmlx.a
INCLUDES	= -I. -I$(MLX_DIR)
LIBS		= -L$(MLX_DIR) -lmlx -lXext -lX11 -lm

SRCS		= main.c window.c camera.c render.c hit.c lighting.c \
			  sphere.c plane.c cylinder.c cylinder_utils.c vec3.c vec3_math.c \
			  parsing/parser.c parsing/parser_elements.c \
			  parsing/parser_objects.c parsing/parser_types.c \
			  parsing/parser_numbers.c parsing/parser_utils.c \
			  parsing/file_load.c parsing/scene.c
OBJS		= $(SRCS:.c=.o)

all: $(NAME)

$(NAME): $(MLX) $(OBJS)
	$(CC) $(CFLAGS) $(OBJS) $(LIBS) -o $(NAME)

$(MLX):
	$(MAKE) -C $(MLX_DIR)

%.o: %.c miniRT.h
	$(CC) $(CFLAGS) $(INCLUDES) -c $< -o $@

clean:
	rm -f $(OBJS)
	$(MAKE) -C $(MLX_DIR) clean

fclean: clean
	rm -f $(NAME)

re: fclean
	$(MAKE) all

.PHONY: all clean fclean re
