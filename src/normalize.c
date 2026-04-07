/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   normalize.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: parenas- <parenas-@student.42malaga.com    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/03/30 14:11:24 by parenas-          #+#    #+#             */
/*   Updated: 2026/04/06 13:14:57 by parenas-         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../include/push_swap.h"

static int	get_rank(t_stack *stack, int value);
static void	assign_ranks(t_stack *stack, int *ranks);
void		normalize_stack(t_stack **stack);

void	normalize_stack(t_stack **stack)
{
	t_stack	*current;
	int		*ranks;
	int		i;

	ranks = malloc(sizeof(int) * ft_lstsize(*stack));
	if (!ranks)
		return ;
	assign_ranks(*stack, ranks);
	current = *stack;
	i = 0;
	while (current)
	{
		current->value = ranks[i++];
		current = current->next;
	}
	free(ranks);
}

static int	get_rank(t_stack *stack, int value)
{
	int	rank;

	rank = 0;
	while (stack)
	{
		if (stack->value < value)
			rank++;
		stack = stack->next;
	}
	return (rank);
}

static void	assign_ranks(t_stack *stack, int *ranks)
{
	t_stack	*head;
	int		i;

	head = stack;
	i = 0;
	while (stack)
	{
		ranks[i++] = get_rank(head, stack->value);
		stack = stack->next;
	}
}
