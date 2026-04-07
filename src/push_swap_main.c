/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   push_swap_main.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: parenas- <parenas-@student.42malaga.com    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/03/09 13:23:26 by parenas-          #+#    #+#             */
/*   Updated: 2026/04/07 10:41:18 by parenas-         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../include/push_swap.h"
#include <stdio.h>

int	check_dups(t_stack **a)
{
	t_stack	*current;
	t_stack	*tmp;

	current = *a;
	while (current)
	{
		tmp = current->next;
		while (tmp)
		{
			if (current->value == tmp->value)
			{
				free_stack(a);
				ft_error();
			}
			tmp = tmp->next;
		}
		current = current->next;
	}
	return (0);
}

int	main(int argc, char **argv)
{
	t_stack	*a;
	t_stack	*b;

	a = NULL;
	b = NULL;
	if (argc < 2)
		return (0);
	if (argc >= 2)
		a = parse_input(argc, argv);
	if (!a)
		ft_error();
	check_dups(&a);
	b = NULL;
	sort(&a, &b);
	free_stack(&a);
	free_stack(&b);
	return (0);
}
