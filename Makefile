NAME		= miniRT
CC			= cc
CFLAGS		= -Wall -Wextra -Werror -std=c17 -O3 -flto
ifdef WITH_BONUS
CFLAGS		+= -D BONUS=1
LIBS		+= -lpthread
THREAD_SRC	= threads_bonus.c
else
THREAD_SRC	= threads.c
endif
MLX_DIR		= minilibx-linux
MLX			= $(MLX_DIR)/libmlx.a
INCLUDES	= -I. -I$(MLX_DIR)
LIBS		= -L$(MLX_DIR) -lmlx -lXext -lX11 -lm

SRCS		= vec3.c vec3_math.c ray.c camera.c sphere.c plane.c \
			  cylinder.c cylinder_utils.c hit.c lighting.c color.c \
			  render.c upscale.c upscale_utils.c events.c controls.c keys.c game.c game_update.c monster.c monster_limbs.c \
			  loop.c hud.c hit_any.c menu.c menu_apply.c window.c hud_draw.c \
			  font.c font_data.c font_data2.c bonus.c main.c $(THREAD_SRC) \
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
	rm -f $(OBJS) threads.o threads_bonus.o

fclean: clean
	rm -f $(NAME)

re: fclean
	$(MAKE) all

bonus: fclean
	$(MAKE) all WITH_BONUS=1

.PHONY: all clean fclean re bonus
