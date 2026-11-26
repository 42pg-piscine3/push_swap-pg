/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_medium_chunk.c                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mdass-ka <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/26 15:16:03 by mdass-ka          #+#    #+#             */
/*   Updated: 2026/11/26 17:03:20 by mdass-ka         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

static void	push_chunks(t_stack **a, t_stack **b, int *sorted, int size)
{
	int	i;
	int	chunk;
	int	rank;

	i = 0;
	chunk = (ft_sqrt(size) * 3) / 2;
	if (chunk < 1)
		chunk = 1;
	while (*a)
	{
		rank = get_rank(sorted, size, (*a)->value);
		if (rank <= i)
		{
			pb(a, b);
			rb(b);
			i++;
		}
		else if (rank <= i + chunk)
		{
			pb(a, b);
			i++;
		}
		else
			ra(a);
	}
}

static int	find_rank_pos(t_stack *b, int *sorted, int total, int target_rank)
{
	int	pos;

	pos = 0;
	while (b)
	{
		if (get_rank(sorted, total, b->value) == target_rank)
			return (pos);
		pos++;
		b = b->next;
	}
	return (-1);
}

static void	pull_back_to_a(t_stack **a, t_stack **b, int *sorted, int total)
{
	int	b_size;
	int	pos;

	while (*b)
	{
		b_size = stack_size(*b);
		pos = find_rank_pos(*b, sorted, total, b_size - 1);
		if (pos <= b_size / 2)
		{
			while (get_rank(sorted, total, (*b)->value) != b_size - 1)
				rb(b);
		}
		else
		{
			while (get_rank(sorted, total, (*b)->value) != b_size - 1)
				rrb(b);
		}
		pa(a, b);
	}
}

void	sort_medium_chunk(t_stack **stack_a, t_stack **stack_b)
{
	int	*sorted;
	int	size;

	size = stack_size(*stack_a);
	if (size <= 1)
		return ;
	sorted = build_sorted_array(*stack_a, size);
	if (!sorted)
		return ;
	push_chunks(stack_a, stack_b, sorted, size);
	pull_back_to_a(stack_a, stack_b, sorted, size);
	free(sorted);
}
