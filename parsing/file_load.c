#include "miniRT.h"

int mini_rt_has_rt_extension(const char *path)
{
    size_t  len;

    if (path == NULL)
        return (0);
    len = 0;
    while (path[len] != '\0')
        len++;
    if (len < 3)
        return (0);
    if (path[len - 3] != '.')
        return (0);
    if (path[len - 2] != 'r')
        return (0);
    if (path[len - 1] != 't')
        return (0);
    return (1);
}

int mini_rt_read_file(const char *path, char **content)
{
    int     fd;
    ssize_t bytes_read;
    size_t  total;
    size_t  capacity;
    size_t  index;
    char    buffer[4096];
    char    *result;
    char    *tmp;

    if (content == NULL || mini_rt_has_rt_extension(path) == 0)
        return (0);
    *content = NULL;
    fd = open(path, O_RDONLY);
    if (fd < 0)
        return (0);
    capacity = 4096;
    total = 0;
    result = malloc(capacity + 1);
    if (result == NULL)
        return (close(fd), 0);
    bytes_read = read(fd, buffer, sizeof(buffer));
    while (bytes_read > 0)
    {
        if (total + (size_t)bytes_read + 1 > capacity)
        {
            while (total + (size_t)bytes_read + 1 > capacity)
                capacity = capacity * 2;
            tmp = realloc(result, capacity + 1);
            if (tmp == NULL)
                return (free(result), close(fd), 0);
            result = tmp;
        }
        index = 0;
        while (index < (size_t)bytes_read)
        {
            result[total + index] = buffer[index];
            index++;
        }
        total += (size_t)bytes_read;
        bytes_read = read(fd, buffer, sizeof(buffer));
    }
    if (bytes_read < 0)
        return (free(result), close(fd), 0);
    result[total] = '\0';
    *content = result;
    close(fd);
    return (1);
}