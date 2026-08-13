#include "miniRT.h"

double	hit_sphere(t_sphere sphere, t_ray ray)
{
	t_vec3	L;
	double	a;
	double	b;
	double	c;
	double	delta;

	L = vec3_sub(ray.origin, sphere.center);
	a = vec3_dot(ray.direction, ray.direction);
	b = 2 * vec3_dot(L, ray.direction);
	c = vec3_dot(L, L) - sphere.radius * sphere.radius;
	delta = b * b - 4 * a * c;
	if (delta < 0)
		return (-1);
	return ((-b - sqrt(delta)) / (2 * a));
}
