#include "miniRT.h"

t_vec3 ray_at(t_ray ray, double t)
{
    t_vec3 final;

    final = vec3_add(ray.origin, vec3_scale(t, ray.direction));

    return (final);
}


