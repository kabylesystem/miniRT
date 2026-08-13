#include "miniRT.h"

t_ray ray_for_pixel(int x, int y, int W, int H)
{
	double	u;
	double	v; 
	t_ray	ray;
	t_vec3	P_pixel;

	u = 2 * ((double)x / ((double)W - 1)) - 1;
	v = 1 - (2 * ((double)y / ((double)H - 1)));
	
	P_pixel = vec3_new(u, v, -1);
	ray.origin = vec3_new(0,0,0);
	ray.direction = vec3_normalize(vec3_sub(P_pixel, ray.origin));

	return (ray);
}
