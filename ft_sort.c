/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_sort.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mdass-ka <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/04 13:00:40 by mdass-ka          #+#    #+#             */
/*   Updated: 2026/11/15 21:05:52 by mdass-ka         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

static int	find_min_index(t_stack *stack)
{
	int	min_val;
	int	min_idx;
	int	curr_idx;

	if (!stack)
		return (-1);
	min_val = stack->value;
	min_idx = 0;
	curr_idx = 0;
	while (stack)
	{
		if (stack->value < min_val)
		{
			min_val = stack->value;
			min_idx = curr_idx;
		}
		stack = stack->next;
		curr_idx++;
	}
	return (min_idx);
}

void	sort_three(t_stack **stack_a)
{
	int	first;
	int	second;
	int	third;

	if (!stack_a || !*stack_a || !(*stack_a)->next || !(*stack_a)->next->next)
		return ;
	first = (*stack_a)->value;
	second = (*stack_a)->next->value;
	third = (*stack_a)->next->next->value;
	if (first > second && second < third && first < third)
		sa(stack_a);
	else if (first > second && second > third)
	{
		sa(stack_a);
		rra(stack_a);
	}
	else if (first > second && second < third && first > third)
		ra(stack_a);
	else if (first < second && second > third && first < third)
	{
		sa(stack_a);
		ra(stack_a);
	}
	else if (first < second && second > third && first > third)
		rra(stack_a);
}

void	sort_four(t_stack **stack_a, t_stack **stack_b)
{
	int	min_idx;

	if (!stack_a || !*stack_a || compute_disorder(*stack_a) == 0)
		return ;
	min_idx = find_min_index(*stack_a);
	if (min_idx == 1)
		ra(stack_a);
	else if (min_idx == 2)
	{
		ra(stack_a);
		ra(stack_a);
	}
	else if (min_idx == 3)
		rra(stack_a);
	if (compute_disorder(*stack_a) != 0)
	{
		pb(stack_a, stack_b);
		sort_three(stack_a);
		pa(stack_a, stack_b);
	}
}
