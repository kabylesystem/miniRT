/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   miniRT.h                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ynabti <ynabti@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/06/19 14:12:41 by ynabti            #+#    #+#             */
/*   Updated: 2026/08/12 18:47:03 by ynabti           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef MINIRT_H
# define MINIRT_H

# include <fcntl.h>
# include <limits.h>
# include <math.h>
# include <stddef.h>
# include <stdlib.h>
# include <unistd.h>
# include "mlx.h"

# define MIN_W 800
# define MIN_H 600
# define MENU_ROWS 4
# define THREADS 8
# define HEART_SIZE 48
# define EPSILON 0.000001
# define MOVE_STEP 0.12
# define TURN_STEP 0.04
# define MOUSE_SENS 0.0035
# define MAX_MONSTERS 6
# define PART_COUNT 10
# define MONSTER_RADIUS 2.0
# define START_LIVES 3
# define CHECK_SIZE 2.0
# define SPEC_STRENGTH 0.6
# define SPEC_SHININESS 64.0
# define KEY_ESC 65307
# define KEY_TAB 65289
# define KEY_W 119
# define KEY_Z 122
# define KEY_C 99
# define KEY_G 103
# define KEY_M 109
# define KEY_SPACE 32
# define KEY_A 97
# define KEY_S 115
# define KEY_D 100
# define KEY_Q 113
# define KEY_E 101
# define KEY_LEFT 65361
# define KEY_UP 65362
# define KEY_RIGHT 65363
# define KEY_DOWN 65364

# ifndef BONUS
#  define BONUS 0
# endif

typedef struct s_vec3
{
	double	x;
	double	y;
	double	z;
}	t_vec3;

typedef struct s_ray
{
	t_vec3	origin;
	t_vec3	direction;
}	t_ray;

typedef struct s_color
{
	int	r;
	int	g;
	int	b;
}	t_color;

typedef struct s_sphere
{
	t_vec3	center;
	double	diameter;
	t_color	color;
}	t_sphere;

typedef struct s_plane
{
	t_vec3	point;
	t_vec3	normal;
	t_color	color;
}	t_plane;

typedef struct s_cylinder
{
	t_vec3	center;
	t_vec3	axis;
	double	diameter;
	double	height;
	t_color	color;
}	t_cylinder;

typedef struct s_ambient
{
	double	ratio;
	t_color	color;
}	t_ambient;

typedef struct s_camera
{
	t_vec3	position;
	t_vec3	orientation;
	double	fov;
	int		width;
	int		height;
	t_vec3	right;
	t_vec3	up;
	double	half_w;
	double	half_h;
}	t_camera;

typedef struct s_light
{
	t_vec3			position;
	double			brightness;
	t_color			color;
	struct s_light	*next;
}	t_light;

typedef enum e_object_type
{
	OBJ_SPHERE,
	OBJ_PLANE,
	OBJ_CYLINDER
}	t_object_type;

typedef union u_shape
{
	t_sphere	sphere;
	t_plane		plane;
	t_cylinder	cylinder;
}	t_shape;

typedef struct s_object
{
	t_object_type	type;
	t_shape			data;
	struct s_object	*next;
}	t_object;

typedef struct s_monster
{
	int			alive;
	int			hp;
	int			respawn;
	double		speed;
	double		phase;
	double		size;
	t_vec3		pos;
	t_object	parts[PART_COUNT];
}	t_monster;

typedef enum e_action
{
	ACT_FWD,
	ACT_BACK,
	ACT_LEFT,
	ACT_RIGHT,
	ACT_UP,
	ACT_DOWN,
	ACT_TURN_L,
	ACT_TURN_R,
	ACT_TURN_U,
	ACT_TURN_D,
	ACT_COUNT
}	t_action;

typedef struct s_job
{
	struct s_app	*app;
	int				start;
	int				end;
	int				step;
	int				tid;
	void			(*fn)(struct s_app *app, int y);
}	t_job;

typedef struct s_text
{
	int	x;
	int	y;
	int	scale;
	int	color;
}	t_text;

typedef struct s_game
{
	int				active;
	int				done;
	int				score;
	int				kills;
	int				lives;
	int				wave;
	int				shots;
	int				aim_hot;
	int				mouse_look;
	unsigned int	seed;
	double			floor_y;
	double			size;
	double			speed_k;
	int				hurt;
}	t_game;

typedef struct s_scene
{
	int			has_ambient;
	int			has_camera;
	int			light_count;
	int			object_count;
	t_ambient	ambient;
	t_camera	camera;
	t_light		*lights;
	t_object	*objects;
	int			monster_count;
	t_monster	monsters[MAX_MONSTERS];
}	t_scene;

typedef struct s_hit
{
	double			t;
	t_vec3			point;
	t_vec3			normal;
	t_color			color;
	struct s_object	*obj;
}	t_hit;

typedef struct s_img
{
	void	*ptr;
	char	*addr;
	int		bpp;
	int		line_len;
	int		endian;
	int		w;
	int		h;
	int		*low;
	int		*rows;
	int		lw;
	int		lh;
	int		scale;
}	t_img;

typedef struct s_app
{
	void	*mlx;
	void	*win;
	t_img	img;
	t_scene	scene;
	t_game	game;
	int		held[ACT_COUNT];
	int		dirty;
	int		move_scale;
	int		scale;
	int		row;
	int		budget;
	int		screen_w;
	int		screen_h;
	int		menu;
	int		setting[MENU_ROWS];
}	t_app;

t_vec3	vec3_new(double x, double y, double z);
t_vec3	vec3_add(t_vec3 a, t_vec3 b);
t_vec3	vec3_sub(t_vec3 a, t_vec3 b);
t_vec3	vec3_scale(double a, t_vec3 t);
double	vec3_dot(t_vec3 a, t_vec3 b);
double	vec3_length(t_vec3 a);
t_vec3	vec3_normalize(t_vec3 a);
t_vec3	vec3_cross(t_vec3 a, t_vec3 b);
t_vec3	ray_at(t_ray ray, double t);

int		hit_sphere(t_sphere sphere, t_ray ray, double *t);
int		hit_plane(t_plane plane, t_ray ray, double *t);
int		hit_cylinder(t_cylinder cyl, t_ray ray, double *t);
double	cyl_valid_body_t(t_cylinder c, t_ray ray, double t, double h);
double	cyl_cap_t(t_vec3 center, t_vec3 axis, t_ray ray, double r);
t_vec3	sphere_normal(t_sphere sphere, t_vec3 point);
t_vec3	cylinder_normal(t_cylinder cyl, t_vec3 point);

int		hit_object(t_object *obj, t_ray ray, double *t);
int		closest_hit(t_scene *scene, t_ray ray, t_hit *hit);
int		any_hit(t_scene *scene, t_ray ray, double max_t);
void	upscale(t_app *app);
void	upscale_row(t_app *app, int y);
int		lerp(int a, int b, int t);
int		coord(int out, int scale, int max, int *t);
int		in_shadow(t_scene *scene, t_hit hit, t_light *light);
t_color	shade(t_scene *scene, t_hit hit);

t_vec3	camera_right(t_vec3 forward);
void	camera_setup(t_camera *cam);
t_ray	camera_ray(t_camera cam, int px, int py);
t_color	checker_color(t_vec3 point, t_color color);
double	specular_term(t_hit hit, t_vec3 ldir, t_vec3 eye);
void	put_pixel(t_img *img, int x, int y, int color);
void	draw_crosshair(t_img *img, int hot);
int		render_pass(t_app *app);
void	render_row(t_app *app, int y);
t_job	make_job(int start, int end, int step, void (*fn)(t_app *app, int y));
void	run_rows(t_app *app, t_job job);
int		render_speedup(void);
void	draw_frame(t_app *app);
void	draw_hud(t_app *app);
int		color_to_int(t_color c);
t_color	color_scale(t_color c, double f);
t_color	color_add(t_color a, t_color b);

int		on_key(int key, t_app *app);
int		on_key_release(int key, t_app *app);
int		on_close(t_app *app);
int		on_expose(t_app *app);
int		on_loop(t_app *app);
int		on_mouse_move(int x, int y, t_app *app);
int		on_mouse_press(int button, int x, int y, t_app *app);
void	game_shoot(t_app *app);
int		key_action(int key);
void	toggle_mouse_look(t_app *app);
void	camera_turn(t_camera *cam, double yaw, double pitch);
int		update_camera(t_app *app);
void	game_start(t_app *app);
void	game_defaults(t_game *game);
void	game_update(t_app *app);
void	spawn_monster(t_app *app, t_monster *m);
double	game_rand(t_app *app);
void	build_monster(t_monster *m, t_vec3 facing);
int		monster_index(t_scene *scene, t_object *obj);
void	install_hooks(t_app *app);
void	compute_scale(t_app *app);
int		create_window(t_app *app, double frac);
int		resize_window(t_app *app, double frac);
void	draw_menu(t_app *app);
void	menu_click(t_app *app, int x, int y);
void	menu_toggle(t_app *app);
void	menu_apply(t_app *app, int row);
void	darken_panel(t_img *img);
int		menu_scale(int w);
int		text_width(const char *s, int scale);
char	*glyph(char c);
void	draw_text(t_img *img, t_text t, const char *s);
t_text	text_at(int x, int y, int scale, int color);
char	*glyph_letter(char c);
void	draw_lives(t_app *app);
void	tint_border(t_img *img, int band);
void	build_limbs(t_monster *m, t_vec3 r);
t_color	rgb(int r, int g, int b);
int		error_exit(const char *msg);

int		mini_rt_has_rt_extension(const char *path);
int		mini_rt_read_file(const char *path, char **content);
void	scene_init(t_scene *scene);
void	scene_free(t_scene *scene);
int		scene_add_light(t_scene *scene, t_light *light);
int		scene_add_object(t_scene *scene, t_object *object);
void	skip_spaces(char **cursor);
char	*next_token(char **cursor);
int		parse_digit(char c);
int		parse_sign(const char *s, int *i);
int		parse_int_token(char **cursor, int *value);
int		parse_double_token(char **cursor, double *value);
int		parse_vec3_token(char **cursor, t_vec3 *value);
int		parse_color_token(char **cursor, t_color *color);
int		parse_ambient_line(char **cursor, t_scene *scene);
int		parse_camera_line(char **cursor, t_scene *scene);
int		parse_light_line(char **cursor, t_scene *scene);
int		parse_sphere_line(char **cursor, t_scene *scene);
int		parse_plane_line(char **cursor, t_scene *scene);
int		parse_cylinder_line(char **cursor, t_scene *scene);
int		parse_scene_file(const char *path, t_scene *scene);

#endif
