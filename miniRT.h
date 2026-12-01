/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   miniRT.h                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ynabti <ynabti@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/06/19 14:12:41 by ynabti            #+#    #+#             */
/*   Updated: 2026/12/01 10:00:00 by ynabti           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef MINIRT_H
# define MINIRT_H

# include <fcntl.h>
# include <math.h>
# include <stdlib.h>
# include <unistd.h>
# include "mlx.h"

# define WIDTH 1280
# define HEIGHT 720
# define EPSILON 0.000001
# define SHADOW_BIAS 0.0001
# define PI 3.14159265358979323846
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

typedef enum e_type
{
	SPHERE,
	PLANE,
	CYLINDER
}	t_type;

typedef struct s_object
{
	t_type			type;
	t_vec3			pos;
	t_vec3			dir;
	double			diameter;
	double			height;
	t_color			color;
	struct s_object	*next;
}	t_object;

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
	t_vec3	right;
	t_vec3	up;
	double	half_w;
	double	half_h;
}	t_camera;

typedef struct s_light
{
	t_vec3	position;
	double	brightness;
	t_color	color;
}	t_light;

typedef struct s_scene
{
	int			has_ambient;
	int			has_camera;
	int			has_light;
	t_ambient	ambient;
	t_camera	camera;
	t_light		light;
	t_object	*objects;
}	t_scene;

typedef struct s_hit
{
	double	t;
	t_vec3	point;
	t_vec3	normal;
	t_color	color;
}	t_hit;

typedef struct s_app
{
	void	*mlx;
	void	*win;
	void	*img;
	char	*addr;
	int		bpp;
	int		line_len;
	int		endian;
	t_scene	scene;
}	t_app;

t_vec3		vec3_new(double x, double y, double z);
t_vec3		vec3_add(t_vec3 a, t_vec3 b);
t_vec3		vec3_sub(t_vec3 a, t_vec3 b);
t_vec3		vec3_scale(double k, t_vec3 v);
double		vec3_dot(t_vec3 a, t_vec3 b);
double		vec3_length(t_vec3 v);
t_vec3		vec3_normalize(t_vec3 v);
t_vec3		vec3_cross(t_vec3 a, t_vec3 b);
t_vec3		ray_at(t_ray ray, double t);

int			hit_sphere(t_object *sp, t_ray ray, double *t);
double		plane_t(t_vec3 point, t_vec3 normal, t_ray ray);
int			hit_plane(t_object *pl, t_ray ray, double *t);
int			hit_cylinder(t_object *cy, t_ray ray, double *t);
double		closest_t(double a, double b);
double		cyl_body_t(t_object *cy, t_ray ray, double t);
double		cyl_cap_t(t_vec3 center, t_vec3 axis, t_ray ray, double r);
t_vec3		cylinder_normal(t_object *cy, t_vec3 point);
int			hit_object(t_object *obj, t_ray ray, double *t);
int			closest_hit(t_scene *scene, t_ray ray, t_hit *hit);
t_color		shade(t_scene *scene, t_hit hit);
int			color_to_int(t_color c);

void		camera_setup(t_camera *cam);
t_ray		camera_ray(t_camera *cam, int px, int py);
void		render(t_app *app);
void		install_hooks(t_app *app);
int			close_app(t_app *app);
void		free_app(t_app *app);
int			error_exit(const char *msg);

const char	*parse_scene_file(const char *path, t_scene *scene);
char		*read_file(const char *path);
int			has_rt_extension(const char *path);
int			is_same(const char *a, const char *b);
char		*next_token(char **cursor);
int			str_len(const char *s);
int			parse_triplet(char **cursor, double v[3]);
int			parse_number(char **cursor, double *value);
int			parse_vec3(char **cursor, t_vec3 *vec);
int			parse_direction(char **cursor, t_vec3 *dir);
int			parse_color(char **cursor, t_color *color);
int			parse_ambient(char **cursor, t_scene *scene);
int			parse_camera(char **cursor, t_scene *scene);
int			parse_light(char **cursor, t_scene *scene);
int			parse_sphere(char **cursor, t_scene *scene);
int			parse_plane(char **cursor, t_scene *scene);
int			parse_cylinder(char **cursor, t_scene *scene);
t_object	*add_object(t_scene *scene, t_type type);
void		scene_init(t_scene *scene);
void		scene_free(t_scene *scene);

#endif
