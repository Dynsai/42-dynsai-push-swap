/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   sort_operations.c                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: parenas- <parenas-@student.42malaga.com    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/03/30 13:33:49 by parenas-          #+#    #+#             */
/*   Updated: 2026/04/06 13:15:50 by parenas-         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../include/push_swap.h"

void	sort_swap(t_stack **stack, char *s);
void	sort_rotate(t_stack **stack, char *s);
void	sort_rrotate(t_stack **stack, char *s);
void	sort_push(t_stack **a, t_stack **b, char *s);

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
