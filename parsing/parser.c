/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parser.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ynabti <ynabti@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/07/07 15:48:19 by ynabti            #+#    #+#             */
/*   Updated: 2026/12/01 10:00:00 by ynabti           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "miniRT.h"

static int	parse_element(char *id, char **cursor, t_scene *scene)
{
	if (is_same(id, "A"))
		return (parse_ambient(cursor, scene));
	if (is_same(id, "C"))
		return (parse_camera(cursor, scene));
	if (is_same(id, "L"))
		return (parse_light(cursor, scene));
	if (is_same(id, "sp"))
		return (parse_sphere(cursor, scene));
	if (is_same(id, "pl"))
		return (parse_plane(cursor, scene));
	if (is_same(id, "cy"))
		return (parse_cylinder(cursor, scene));
	return (0);
}

static int	parse_line(char *line, t_scene *scene)
{
	char	*id;

	id = next_token(&line);
	if (id == NULL)
		return (1);
	if (parse_element(id, &line, scene) == 0)
		return (0);
	return (next_token(&line) == NULL);
}

static int	parse_content(char *content, t_scene *scene)
{
	char	*line;

	line = content;
	while (*content)
	{
		if (*content == '\n')
		{
			*content = '\0';
			if (parse_line(line, scene) == 0)
				return (0);
			line = content + 1;
		}
		content++;
	}
	return (parse_line(line, scene));
}

const char	*parse_scene_file(const char *path, t_scene *scene)
{
	char	*content;
	int		ok;

	if (has_rt_extension(path) == 0)
		return ("the scene file must have the .rt extension");
	content = read_file(path);
	if (content == NULL)
		return ("cannot read the scene file");
	ok = parse_content(content, scene);
	free(content);
	if (ok == 0)
		return ("invalid element in the scene file");
	if (!scene->has_ambient || !scene->has_camera || !scene->objects)
		return ("the scene needs A, C and at least one object");
	return (NULL);
}
