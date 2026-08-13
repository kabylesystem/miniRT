/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parser_types.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: naly <naly@student.42.fr>                  +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/08/13 10:00:00 by naly              #+#    #+#             */
/*   Updated: 2026/08/13 10:00:00 by naly             ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "miniRT.h"

int	parse_vec3_token(char **cursor, t_vec3 *value)
{
	if (parse_double_token(cursor, &value->x) == 0)
		return (0);
	if (parse_double_token(cursor, &value->y) == 0)
		return (0);
	if (parse_double_token(cursor, &value->z) == 0)
		return (0);
	return (1);
}

int	parse_color_token(char **cursor, t_color *color)
{
	if (parse_int_token(cursor, &color->r) == 0)
		return (0);
	if (parse_int_token(cursor, &color->g) == 0)
		return (0);
	if (parse_int_token(cursor, &color->b) == 0)
		return (0);
	if (color->r < 0 || color->r > 255)
		return (0);
	if (color->g < 0 || color->g > 255)
		return (0);
	if (color->b < 0 || color->b > 255)
		return (0);
	return (1);
}
