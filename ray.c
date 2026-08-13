#include "miniRT.h"

double hit_sphere(t_sphere sphere, t_ray ray)
{
    t_vec3  L;
    double  

}

t_vec3 ray_at(t_ray ray, double t)
{
    t_vec3 final;

    final = vec3_add(ray.origin, vec3_scale(t, ray.direction));

    return (final);
}


