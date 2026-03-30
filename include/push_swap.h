/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   push_swap.h                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: parenas- <parenas-@student.42malaga.com    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/03/09 13:23:18 by parenas-          #+#    #+#             */
/*   Updated: 2026/03/30 13:45:40 by parenas-         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef PUSH_SWAP_H
# define PUSH_SWAP_H

# define INT_MAX 2147483647
# define INT_MIN -2147483648

# include <stdlib.h>
# include <unistd.h>
//BORRAR ESTE INCLUDE
# include <stdio.h>

//utils
long	ft_atol(const char *nptr);
char	**ft_split(char const *s, char c);
void	ft_error();
int		ft_strlen(const char *s);
int		is_valid_number(char *s, long *num);

//Lists
typedef struct s_stack
{
	int				value;
	struct s_stack	*next;
	struct s_stack	*prev;
}					t_stack;

t_stack	*ft_lstnew(int content);
void	ft_lstadd_front(t_stack **lst, t_stack *node);
void	ft_lstadd_back(t_stack **lst, t_stack *node);
int		ft_lstsize(t_stack *lst);
t_stack	*ft_lstlast(t_stack *lst);
void	free_stack(t_stack **lst);
void	print_stack(t_stack *stack);

//Parsing
t_stack	*parse_input(int argc, char **argv);
int		check_duplicates(t_stack *stack);

//Sorts Operations
void	radix_sort(t_stack **a, t_stack **b);
void	sort_push(t_stack **a, t_stack **b, char *s);
void	sort_rrotate(t_stack **stack, char *s);
void	sort_rotate(t_stack **stack, char *s);
void	sort_swap(t_stack **stack, char *s);

//Sorts Utils
void	print_stack(t_stack *stack); //BORRAR esta funcion de testing
void	push_min(t_stack **a, t_stack **b);
int		find_position(t_stack *stack, int value);
void	sort(t_stack **a, t_stack **b);
int		is_sorted(t_stack *stack);
int		get_min_value(t_stack *stack);
int		get_max_value(t_stack *stack);
void	normalize_stack(t_stack **stack);
int		get_max_bits(t_stack *stack);


#endif