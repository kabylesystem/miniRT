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

# define WIN_W 800
# define WIN_H 600
# define EPSILON 0.000001
# define KEY_ESC 65307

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
}	t_scene;

typedef struct s_hit
{
	double	t;
	t_vec3	point;
	t_vec3	normal;
	t_color	color;
}	t_hit;

typedef struct s_img
{
	void	*ptr;
	char	*addr;
	int		bpp;
	int		line_len;
	int		endian;
}	t_img;

typedef struct s_app
{
	void	*mlx;
	void	*win;
	t_img	img;
	t_scene	scene;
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

int		closest_hit(t_scene *scene, t_ray ray, t_hit *hit);
int		in_shadow(t_scene *scene, t_hit hit, t_light *light);
t_color	shade(t_scene *scene, t_hit hit);

t_ray	camera_ray(t_camera cam, int px, int py);
void	render(t_app *app);
int		color_to_int(t_color c);
t_color	color_scale(t_color c, double f);
t_color	color_add(t_color a, t_color b);

int		on_key(int key, t_app *app);
int		on_close(t_app *app);
int		on_expose(t_app *app);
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
