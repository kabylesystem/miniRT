#include "miniRT.h"

static int dispatch_line(char *token, char **cursor, t_scene *scene)
{
    if (token[0] == 'A' && token[1] == '\0')
        return (parse_ambient_line(cursor, scene));
    if (token[0] == 'C' && token[1] == '\0')
        return (parse_camera_line(cursor, scene));
    if (token[0] == 'L' && token[1] == '\0')
        return (parse_light_line(cursor, scene));
    if (token[0] == 's' && token[1] == 'p' && token[2] == '\0')
        return (parse_sphere_line(cursor, scene));
    if (token[0] == 'p' && token[1] == 'l' && token[2] == '\0')
        return (parse_plane_line(cursor, scene));
    if (token[0] == 'c' && token[1] == 'y' && token[2] == '\0')
        return (parse_cylinder_line(cursor, scene));
    return (0);
}

static int parse_line(char *line, t_scene *scene)
{
    char    *cursor;
    char    *token;
    char    *comment;

    cursor = line;
    skip_spaces(&cursor);
    if (*cursor == '\0')
        return (1);
    comment = cursor;
    while (*comment != '\0')
    {
        if (*comment == '#')
        {
            *comment = '\0';
            break;
        }
        comment++;
    }
    cursor = line;
    skip_spaces(&cursor);
    if (*cursor == '\0')
        return (1);
    token = next_token(&cursor);
    if (token == NULL)
        return (1);
    if (dispatch_line(token, &cursor, scene) == 0)
        return (0);
    skip_spaces(&cursor);
    if (*cursor != '\0')
        return (0);
    return (1);
}

static int parse_content(char *content, t_scene *scene)
{
    char    *line;

    line = content;
    while (*line != '\0')
    {
        if (parse_line(line, scene) == 0)
            return (0);
        while (*line != '\0' && *line != '\n')
            line++;
        if (*line == '\n')
            line++;
    }
    return (1);
}

int parse_scene_file(const char *path, t_scene *scene)
{
    char    *content;
    int     status;

    if (scene == NULL || mini_rt_has_rt_extension(path) == 0)
        return (0);
    scene_init(scene);
    content = NULL;
    if (mini_rt_read_file(path, &content) == 0)
        return (scene_free(scene), 0);
    status = parse_content(content, scene);
    free(content);
    if (status == 0 || scene->has_ambient == 0 || scene->has_camera == 0
        || scene->object_count == 0)
        return (scene_free(scene), 0);
    return (1);
}