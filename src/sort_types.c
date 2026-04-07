/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   sort_types.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: parenas- <parenas-@student.42malaga.com    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/03/18 14:56:28 by parenas-          #+#    #+#             */
/*   Updated: 2026/04/06 13:16:21 by parenas-         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../include/push_swap.h"

static void	sort_two(t_stack **a);
static void	sort_three(t_stack **a);
static void	sort_four(t_stack **a, t_stack **b);
static void	sort_five(t_stack **a, t_stack **b);
void		sort(t_stack **a, t_stack **b);

void	sort(t_stack **a, t_stack **b)
{
	int	size;

	if (!a || !*a || is_sorted(*a))
		return ;
	size = ft_lstsize(*a);
	if (size == 2)
		sort_two(a);
	else if (size == 3)
		sort_three(a);
	else if (size == 4)
		sort_four(a, b);
	else if (size == 5)
		sort_five(a, b);
	else
		radix_sort(a, b);
}

static void	sort_two(t_stack **a)
{
	if ((*a)->value > (*a)->next->value)
		sort_swap(a, "sa\n");
}

static void	sort_three(t_stack **a)
{
	if ((*a)->value > (*a)->next->value
		&& (*a)->value > ft_lstlast(*a)->value)
		sort_rotate(a, "ra\n");
	else if ((*a)->next->value > (*a)->value
		&& (*a)->next->value > ft_lstlast(*a)->value)
		sort_rrotate(a, "rra\n");
	if ((*a)->value > (*a)->next->value)
		sort_swap(a, "sa\n");
}

static void	sort_four(t_stack **a, t_stack **b)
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
	sort_three(a);
	sort_push(b, a, "pa\n");
}

static void	sort_five(t_stack **a, t_stack **b)
{
	push_min(a, b);
	sort_four(a, b);
	sort_push(b, a, "pa\n");
}
