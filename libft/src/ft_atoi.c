/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_atoi.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: smaitre <smaitre@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/11/08 11:36:14 by smaitre           #+#    #+#             */
/*   Updated: 2024/11/15 17:48:16 by smaitre          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"

static int	isspace(unsigned char c)
{
	if (c == ' ' || (c >= 9 && c <= 13))
		return (1);
	return (0);
}

static int	tonum(char c)
{
	return ((int)(c - '0'));
}

int	ft_atoi(const char *nptr)
{
	int		signe;
	long	nb;

	signe = 1;
	nb = 0;
	while (isspace((unsigned char)*nptr))
		nptr++;
	if (*nptr == '+' || *nptr == '-')
	{
		if (*nptr == '-')
			signe = -1;
		nptr++;
	}
	while (*nptr && ft_isdigit((unsigned char)*nptr))
	{
		nb = nb * 10 + tonum(*nptr);
		nptr++;
	}
	return ((int)(signe * nb));
}
