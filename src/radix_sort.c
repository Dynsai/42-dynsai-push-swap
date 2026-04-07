/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   radix_sort.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: parenas- <parenas-@student.42malaga.com    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/03/30 13:35:57 by parenas-          #+#    #+#             */
/*   Updated: 2026/04/06 13:15:32 by parenas-         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../include/push_swap.h"

void	radix_sort(t_stack **a, t_stack **b);
int		find_position(t_stack *stack, int value);
void	push_min(t_stack **a, t_stack **b);
int		get_max_bits(t_stack *stack);

void	radix_sort(t_stack **a, t_stack **b)
{
	int	size;
	int	max_bits;
	int	bit;
	int	i;

	size = ft_lstsize(*a);
	normalize_stack(a);
	max_bits = get_max_bits(*a);
	bit = 0;
	while (bit < max_bits)
	{
		i = 0;
		while (i < size)
		{
			if ((((*a)->value >> bit) & 1) == 0)
				sort_push(a, b, "pb\n");
			else
				sort_rotate(a, "ra\n");
			i++;
		}
		while (*b)
			sort_push(b, a, "pa\n");
		bit++;
	}
}

int	find_position(t_stack *stack, int value)
{
	int	pos;

	pos = 0;
	while (stack)
	{
		if (stack->value == value)
			return (pos);
		pos++;
		stack = stack->next;
	}
	return (pos);
}

void	push_min(t_stack **a, t_stack **b)
{
	int	min;
	int	pos;

	min = get_min_value(*a);
	pos = find_position(*a, min);
	if (pos <= ft_lstsize(*a) / 2)
	{
		while ((*a)->value != min)
			sort_rotate(a, "ra\n");
	}
	else
	{
		while ((*a)->value != min)
			sort_rrotate(a, "rra\n");
	}
	sort_push(a, b, "pb\n");
}

int	get_max_bits(t_stack *stack)
{
	int	max;
	int	bits;

	max = get_max_value(stack);
	bits = 0;
	while (max > 0)
	{
		max >>= 1;
		bits++;
	}
	return (bits);
}
