/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   vec3_math.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ynabti <ynabti@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/06/20 10:41:09 by ynabti            #+#    #+#             */
/*   Updated: 2026/08/09 16:05:31 by ynabti           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "miniRT.h"

double	vec3_length(t_vec3 a)
{
	return (sqrt(a.x * a.x + a.y * a.y + a.z * a.z));
}

t_vec3	vec3_normalize(t_vec3 a)
{
	double	len;

	len = vec3_length(a);
	if (len == 0.0)
		return (vec3_new(0, 0, 0));
	return (vec3_new(a.x / len, a.y / len, a.z / len));
}

t_vec3	vec3_cross(t_vec3 a, t_vec3 b)
{
	return (vec3_new(
			a.y * b.z - a.z * b.y,
			a.z * b.x - a.x * b.z,
			a.x * b.y - a.y * b.x));
}
