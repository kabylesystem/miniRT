auinclude "miniRT.h"

t_vec3 vec3_new(double x, double y, double z)
{
    t_vec3 final;

    final.x = x;
    final.y = y;
    final.z = z;

    return (final);
}

t_vec3 vec3_add(t_vec3 a, t_vec3 b)
{
    t_vec3 final;

    final.x = a.x + b.x;
    final.y = a.y + b.y;
    final.z = a.z + b.z;

    return final;
}

t_vec3 vec3_sub(t_vec3 a, t_vec3 b)
{
    t_vec3 final;

    final.x = a.x - b.x;
    final.y = a.y - b.y;
    final.z = a.z - b.z;

    return (final);
}

t_vec3 vec3_scale(double a, t_vec3 t)
{
    t_vec3 final;

    final.x = t.x * a;
    final.y = t.y * a;
    final.z = t.z * a;

    return (final);
}

double vec3_dot(t_vec3 a, t_vec3 b)
{
    double final;

    final = a.x * b.x + a.y * b.y + a.z * b.z;
    return (final);
}

double vec3_length(t_vec3 a)
{
    double  length;

    length = sqrt((a.x * a.x) + (a.y * a.y) + (a.z * a.z));
    
    return (length);
}

t_vec3 vec3_normalize(t_vec3 a)
{
    t_vec3 final;

    double len = 1 / vec3_length(a);

    if (len == 0.0)
        return (vec3_new(0,0,0));

    final.x = a.x * len;
    final.y = a.y * len;
    final.z = a.z * len;

    return (final);
}
