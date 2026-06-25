#ifndef MINIRT_H
# define MINIRT_H

# include <fcntl.h>
# include <limits.h>
# include <math.h>
# include <stddef.h>
# include <stdlib.h>
# include <unistd.h>

typedef struct s_vec3
{
    double  x;
    double  y;
    double  z;
}   t_vec3;

typedef struct s_ray
{
    t_vec3  origin;
    t_vec3  direction;
}   t_ray;

typedef struct s_color
{
    int r;
    int g;
    int b;
}   t_color;

typedef struct s_sphere
{
    t_vec3  center;
    double  diameter;
    t_color color;
}   t_sphere;

typedef struct s_plane
{
    t_vec3  point;
    t_vec3  normal;
    t_color color;
}   t_plane;

typedef struct s_cylinder
{
    t_vec3  center;
    t_vec3  axis;
    double  diameter;
    double  height;
    t_color color;
}   t_cylinder;

typedef struct s_ambient
{
    double  ratio;
    t_color color;
}   t_ambient;

typedef struct s_camera
{
    t_vec3  position;
    t_vec3  orientation;
    double  fov;
}   t_camera;

typedef struct s_light
{
    t_vec3              position;
    double              brightness;
    t_color             color;
    struct s_light      *next;
}   t_light;

typedef enum e_object_type
{
    OBJ_SPHERE,
    OBJ_PLANE,
    OBJ_CYLINDER
}   t_object_type;

typedef struct s_object
{
    t_object_type   type;
    union
    {
        t_sphere    sphere;
        t_plane     plane;
        t_cylinder  cylinder;
    }               data;
    struct s_object *next;
}   t_object;

typedef struct s_scene
{
    int         has_ambient;
    int         has_camera;
    int         light_count;
    int         object_count;
    t_ambient   ambient;
    t_camera    camera;
    t_light     *lights;
    t_object    *objects;
}   t_scene;

t_vec3  vec3_new(double x, double y, double z);
t_vec3  vec3_add(t_vec3 a, t_vec3 b);
t_vec3  vec3_sub(t_vec3 a, t_vec3 b);
t_vec3  vec3_scale(double a, t_vec3 t);
double  vec3_dot(t_vec3 a, t_vec3 b);
double  vec3_length(t_vec3 a);
t_vec3  vec3_normalize(t_vec3 a);

t_vec3  ray_at(t_ray ray, double t);

int     mini_rt_has_rt_extension(const char *path);
int     mini_rt_read_file(const char *path, char **content);

void    scene_init(t_scene *scene);
void    scene_free(t_scene *scene);
int     scene_add_light(t_scene *scene, t_light *light);
int     scene_add_object(t_scene *scene, t_object *object);

void    skip_spaces(char **cursor);
char    *next_token(char **cursor);
int     parse_int_token(char **cursor, int *value);
int     parse_double_token(char **cursor, double *value);
int     parse_vec3_token(char **cursor, t_vec3 *value);
int     parse_color_token(char **cursor, t_color *color);

int     parse_ambient_line(char **cursor, t_scene *scene);
int     parse_camera_line(char **cursor, t_scene *scene);
int     parse_light_line(char **cursor, t_scene *scene);
int     parse_sphere_line(char **cursor, t_scene *scene);
int     parse_plane_line(char **cursor, t_scene *scene);
int     parse_cylinder_line(char **cursor, t_scene *scene);

int     parse_scene_file(const char *path, t_scene *scene);

#endif