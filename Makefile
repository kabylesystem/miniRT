NAME		= miniRT
CC			= cc
CFLAGS		= -Wall -Wextra -Werror -std=c17
MLX_DIR		= minilibx-linux
MLX			= $(MLX_DIR)/libmlx.a
INCLUDES	= -I. -I$(MLX_DIR)
LIBS		= -L$(MLX_DIR) -lmlx -lXext -lX11 -lm

SRCS		= vec3.c vec3_math.c ray.c camera.c sphere.c plane.c \
			  cylinder.c cylinder_utils.c hit.c lighting.c color.c \
			  render.c events.c main.c \
			  parsing/file_load.c parsing/parser.c parsing/parser_ambient.c \
			  parsing/parser_objects.c parsing/parser_types.c \
			  parsing/parser_utils.c parsing/parser_atoi.c parsing/scene.c

OBJS		= $(SRCS:.c=.o)

all: $(NAME)

$(MLX):
	$(MAKE) -C $(MLX_DIR)

$(NAME): $(MLX) $(OBJS)
	$(CC) $(CFLAGS) $(OBJS) $(LIBS) -o $(NAME)

%.o: %.c miniRT.h
	$(CC) $(CFLAGS) $(INCLUDES) -c $< -o $@

clean:
	rm -f $(OBJS)

fclean: clean
	rm -f $(NAME)

re: fclean all

bonus: all

.PHONY: all clean fclean re bonus
