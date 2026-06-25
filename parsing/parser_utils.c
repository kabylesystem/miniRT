#include "miniRT.h"

void skip_spaces(char **cursor)
{
    if (cursor == NULL || *cursor == NULL)
        return;
    while (**cursor == ' ' || **cursor == '\t' || **cursor == '\r'
        || **cursor == '\n' || **cursor == '\f' || **cursor == '\v')
        (*cursor)++;
}

char *next_token(char **cursor)
{
    char    *start;

    if (cursor == NULL || *cursor == NULL)
        return (NULL);
    skip_spaces(cursor);
    if (**cursor == '\0')
        return (NULL);
    start = *cursor;
    while (**cursor != '\0' && **cursor != ' ' && **cursor != '\t'
        && **cursor != '\r' && **cursor != '\n' && **cursor != '\f'
        && **cursor != '\v')
        (*cursor)++;
    if (**cursor != '\0')
    {
        **cursor = '\0';
        (*cursor)++;
    }
    return (start);
}

int parse_int_token(char **cursor, int *value)
{
    char    *token;
    char    *end;
    long    number;

    token = next_token(cursor);
    if (token == NULL)
        return (0);
    number = strtol(token, &end, 10);
    if (end == token || *end != '\0')
        return (0);
    if (number < INT_MIN || number > INT_MAX)
        return (0);
    *value = (int)number;
    return (1);
}

int parse_double_token(char **cursor, double *value)
{
    char    *token;
    char    *end;
    double  number;

    token = next_token(cursor);
    if (token == NULL)
        return (0);
    number = strtod(token, &end);
    if (end == token || *end != '\0' || isfinite(number) == 0)
        return (0);
    *value = number;
    return (1);
}