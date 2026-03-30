/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   bitwise_sort.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: parenas- <parenas-@student.42malaga.com    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/03/18 14:56:28 by parenas-          #+#    #+#             */
/*   Updated: 2026/03/29 19:22:53 by parenas-         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../include/push_swap.h"

static void	sort_three(t_stack **a)
{
	if ((*a)->value > (*a)->next->value
		&& (*a)->value > stack_last(*a)->value)
		sort_rotate(a, "ra\n");
	else if ((*a)->next->value > (*a)->value
		&& (*a)->next->value > stack_last(*a)->value)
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
	if (pos <= stack_size(*a) / 2)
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

static void	radix_sort(t_stack **a, t_stack **b)
{
	int	size;
	int	max_bits;
	int	bit;
	int	i;

	size = stack_size(*a);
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

void	sort(t_stack **a, t_stack **b)
{
	int	size;

	if (!a || !*a || is_sorted(*a))
		return ;
	size = stack_size(*a);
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
	if (pos <= stack_size(*a) / 2)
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

void	sort_two(t_stack **a)
{
	if ((*a)->value > (*a)->next->value)
		sort_swap(a, "sa\n");
}

t_stack	*stack_last(t_stack *stack)
{
	if (!stack)
		return (NULL);
	while (stack->next)
		stack = stack->next;
	return (stack);
}

int	stack_size(t_stack *stack)
{
	int	size;

	size = 0;
	while (stack)
	{
		size++;
		stack = stack->next;
	}
	return (size);
}

void	stack_add_back(t_stack **stack, t_stack *new)
{
	t_stack	*last;

	if (!new)
		return ;
	if (!*stack)
	{
		*stack = new;
		return ;
	}
	last = stack_last(*stack);
	last->next = new;
	new->prev = last;
}

void	sort_swap(t_stack **stack, char *s)
{
	t_stack	*first;
	t_stack	*second;
	t_stack	*third;

	if (!stack || !*stack || !(*stack)->next)
		return ;
	first = *stack;
	second = (*stack)->next;
	third = second->next;
	*stack = second;
	second->prev = NULL;
	second->next = first;
	first->next = third;
	first->prev = second;
	if (third)
		third->prev = first;
	if (s)
		write(1, s, ft_strlen(s));
}

void	sort_rotate(t_stack **stack, char *s)
{
	t_stack	*last;
	t_stack	*first;

	if (!stack || !*stack || !(*stack)->next)
		return ;
	first = *stack;
	*stack = first->next;
	last = *stack;
	(*stack)->prev = NULL;
	while (last->next)
		last = last->next;
	last->next = first;
	first->prev = last;
	first->next = NULL;
	if (s)
		write(1, s, ft_strlen(s));
}

void	sort_rrotate(t_stack **stack, char *s)
{
	t_stack	*last;
	t_stack	*first;

	if (!stack || !*stack || !(*stack)->next)
		return ;
	first = *stack;
	last = *stack;
	while (last->next)
		last = last->next;
	if (last->prev)
		last->prev->next = NULL;
	last->prev = NULL;
	last->next = first;
	first->prev = last;
	*stack = last;
	if (s)
		write(1, s, ft_strlen(s));
}

void	sort_push(t_stack **a, t_stack **b, char *s)
{
	t_stack	*tmp;

	if (!a || !b || !*a)
		return ;
	tmp = *a;
	*a = (*a)->next;
	if (*a)
		(*a)->prev = NULL;
	tmp->next = *b;
	if (*b)
		(*b)->prev = tmp;
	tmp->prev = NULL;
	*b = tmp;
	if (s)
		write(1, s, ft_strlen(s));
}