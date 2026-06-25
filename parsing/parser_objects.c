#include "miniRT.h"

int parse_sphere_line(char **cursor, t_scene *scene)
{
    t_object    *object;

    object = malloc(sizeof(*object));
    if (object == NULL)
        return (0);
    object->type = OBJ_SPHERE;
    if (parse_vec3_token(cursor, &object->data.sphere.center) == 0)
        return (free(object), 0);
    if (parse_double_token(cursor, &object->data.sphere.diameter) == 0)
        return (free(object), 0);
    if (object->data.sphere.diameter <= 0.0)
        return (free(object), 0);
    if (parse_color_token(cursor, &object->data.sphere.color) == 0)
        return (free(object), 0);
    return (scene_add_object(scene, object));
}

int parse_plane_line(char **cursor, t_scene *scene)
{
    t_object    *object;

    object = malloc(sizeof(*object));
    if (object == NULL)
        return (0);
    object->type = OBJ_PLANE;
    if (parse_vec3_token(cursor, &object->data.plane.point) == 0)
        return (free(object), 0);
    if (parse_vec3_token(cursor, &object->data.plane.normal) == 0)
        return (free(object), 0);
    object->data.plane.normal = vec3_normalize(object->data.plane.normal);
    if (object->data.plane.normal.x == 0.0 && object->data.plane.normal.y == 0.0
        && object->data.plane.normal.z == 0.0)
        return (free(object), 0);
    if (parse_color_token(cursor, &object->data.plane.color) == 0)
        return (free(object), 0);
    return (scene_add_object(scene, object));
}

int parse_cylinder_line(char **cursor, t_scene *scene)
{
    t_object    *object;

    object = malloc(sizeof(*object));
    if (object == NULL)
        return (0);
    object->type = OBJ_CYLINDER;
    if (parse_vec3_token(cursor, &object->data.cylinder.center) == 0)
        return (free(object), 0);
    if (parse_vec3_token(cursor, &object->data.cylinder.axis) == 0)
        return (free(object), 0);
    object->data.cylinder.axis = vec3_normalize(object->data.cylinder.axis);
    if (object->data.cylinder.axis.x == 0.0 && object->data.cylinder.axis.y == 0.0
        && object->data.cylinder.axis.z == 0.0)
        return (free(object), 0);
    if (parse_double_token(cursor, &object->data.cylinder.diameter) == 0)
        return (free(object), 0);
    if (parse_double_token(cursor, &object->data.cylinder.height) == 0)
        return (free(object), 0);
    if (object->data.cylinder.diameter <= 0.0 || object->data.cylinder.height <= 0.0)
        return (free(object), 0);
    if (parse_color_token(cursor, &object->data.cylinder.color) == 0)
        return (free(object), 0);
    return (scene_add_object(scene, object));
}