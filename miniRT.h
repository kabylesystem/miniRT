#ifndef MINIRT_H
# define MINIRT_H

#include <math.h>

typedef struct s_vec3
{
    double  x;
    double  y;
    double  z;
}   t_vec3;

typedef struct s_ray
{
    t_vec3 origin;
    t_vec3 direction;
}   t_ray;

typedef struct s_sphere
{
    double radius; 
    t_vec3 center;
}   t_sphere;

#endif
