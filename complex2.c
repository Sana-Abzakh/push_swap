#include "push_swap.h"
#include <limits.h>
#include <stdlib.h>

typedef struct s_cost
{
	int			cost_a;
	int			cost_b;
	int			total;
}				t_cost;

static int	is_sorted_asc(t_stack *stack)
{
	while (stack && stack->next)
	{
		if (stack->value > stack->next->value)
			return (0);
		stack = stack->next;
	}
	return (1);
}

static void	sort_int_array(int *arr, int size)
{
	int	i;
	int	j;
	int	tmp;

	i = -1;
	while (++i < size)
	{
		j = i;
		while (++j < size)
		{
			if (arr[i] > arr[j])
			{
				tmp = arr[i];
				arr[i] = arr[j];
				arr[j] = tmp;
			}
		}
	}
}

static int	find_index_pos(int *sorted, int size, int val)
{
	int	left;
	int	right;
	int	mid;

	left = 0;
	right = size - 1;
	while (left <= right)
	{
		mid = left + (right - left) / 2;
		if (sorted[mid] == val)
			return (mid);
		if (sorted[mid] < val)
			left = mid + 1;
		else
			right = mid - 1;
	}
	return (-1);
}

static void	assign_indices(t_stack *stack, int size)
{
	int		*sorted;
	t_stack	*curr;
	int		i;

	if (!stack || size <= 0)
		return ;
	sorted = malloc(sizeof(int) * size);
	if (!sorted)
		return ;
	curr = stack;
	i = 0;
	while (curr)
	{
		sorted[i++] = curr->value;
		curr = curr->next;
	}
	sort_int_array(sorted, size);
	curr = stack;
	while (curr)
	{
		curr->index = find_index_pos(sorted, size, curr->value);
		curr = curr->next;
	}
	free(sorted);
}

static void	sort_three_a(t_ps *ps)
{
	int	a;
	int	b;
	int	c;

	if (!ps->a || !ps->a->next || !ps->a->next->next)
		return ;
	a = ps->a->index;
	b = ps->a->next->index;
	c = ps->a->next->next->index;
	if (a > b && b < c && a < c)
		do_sa(ps);
	else if (a > b && b > c)
	{
		do_sa(ps);
		do_rra(ps);
	}
	else if (a > b && b < c && a > c)
		do_ra(ps);
	else if (a < b && b > c && a < c)
	{
		do_sa(ps);
		do_ra(ps);
	}
	else if (a < b && b > c && a > c)
		do_rra(ps);
}

/* Single-pass bucket push: lower bucket sinks deeper in B */
static void	bucket_push_to_b(t_ps *ps, int total_size)
{
	int	bucket_mid;
	int	size_a;

	bucket_mid = total_size / 2;
	size_a = stack_size(ps->a);
	while (size_a > 3 && !is_sorted_asc(ps->a))
	{
		do_pb(ps);
		size_a--;
		if (ps->b && ps->b->next && ps->b->index < bucket_mid)
			do_rb(ps);
	}
}

/* Returns the node position (0-based from top) in stack A for target insertion */
static int	get_target_pos_a(t_stack *a, int b_idx)
{
	t_stack	*curr;
	int		best_idx;
	int		best_pos;
	int		min_idx;
	int		min_pos;
	int		pos;

	best_idx = INT_MAX;
	best_pos = -1;
	min_idx = INT_MAX;
	min_pos = 0;
	pos = 0;
	curr = a;
	while (curr)
	{
		if (curr->index < min_idx)
		{
			min_idx = curr->index;
			min_pos = pos;
		}
		if (curr->index > b_idx && curr->index < best_idx)
		{
			best_idx = curr->index;
			best_pos = pos;
		}
		curr = curr->next;
		pos++;
	}
	if (best_pos != -1)
		return (best_pos);
	return (min_pos);
}

static int	abs_val(int x)
{
	return (x < 0 ? -x : x);
}

static int	max_val(int a, int b)
{
	return (a > b ? a : b);
}

/*
** Signed rotation cost:
** positive => forward rotations (ra / rb)
** negative => reverse rotations (rra / rrb)
*/
static t_cost	calc_node_cost(int pos_a, int size_a, int pos_b, int size_b)
{
	t_cost	c;
	int		fwd_a;
	int		rev_a;
	int		fwd_b;
	int		rev_b;

	fwd_a = pos_a;
	rev_a = -(size_a - pos_a);
	fwd_b = pos_b;
	rev_b = -(size_b - pos_b);
	c.cost_a = (abs_val(fwd_a) <= abs_val(rev_a)) ? fwd_a : rev_a;
	c.cost_b = (abs_val(fwd_b) <= abs_val(rev_b)) ? fwd_b : rev_b;
	if ((c.cost_a >= 0 && c.cost_b >= 0) || (c.cost_a <= 0 && c.cost_b <= 0))
		c.total = max_val(abs_val(c.cost_a), abs_val(c.cost_b)) + 1;
	else
		c.total = abs_val(c.cost_a) + abs_val(c.cost_b) + 1;
	return (c);
}

static void	execute_rotations(t_ps *ps, t_cost c)
{
	while (c.cost_a > 0 && c.cost_b > 0)
	{
		do_rr(ps);
		c.cost_a--;
		c.cost_b--;
	}
	while (c.cost_a < 0 && c.cost_b < 0)
	{
		do_rrr(ps);
		c.cost_a++;
		c.cost_b++;
	}
	while (c.cost_a > 0 && c.cost_a--)
		do_ra(ps);
	while (c.cost_a < 0 && c.cost_a++)
		do_rra(ps);
	while (c.cost_b > 0 && c.cost_b--)
		do_rb(ps);
	while (c.cost_b < 0 && c.cost_b++)
		do_rrb(ps);
}

static void	turk_insert_all_from_b(t_ps *ps)
{
	t_stack	*curr_b;
	t_cost	best;
	t_cost	cand;
	int		pos_b;
	int		pos_a;
	int		size_a;
	int		size_b;

	while (ps->b)
	{
		size_a = stack_size(ps->a);
		size_b = stack_size(ps->b);
		best.total = INT_MAX;
		pos_b = 0;
		curr_b = ps->b;
		while (curr_b)
		{
			pos_a = get_target_pos_a(ps->a, curr_b->index);
			cand = calc_node_cost(pos_a, size_a, pos_b, size_b);
			if (cand.total < best.total)
				best = cand;
			curr_b = curr_b->next;
			pos_b++;
		}
		execute_rotations(ps, best);
		do_pa(ps);
	}
}

static void	align_min_to_top(t_ps *ps)
{
	t_stack	*curr;
	int		min_pos;
	int		pos;
	int		size_a;

	min_pos = 0;
	pos = 0;
	curr = ps->a;
	while (curr)
	{
		if (curr->index == 0)
		{
			min_pos = pos;
			break ;
		}
		curr = curr->next;
		pos++;
	}
	size_a = stack_size(ps->a);
	if (min_pos <= size_a / 2)
		while (min_pos-- > 0)
			do_ra(ps);
	else
		while (min_pos++ < size_a)
			do_rra(ps);
}

void	sort_hybrid_turk(t_ps *ps)
{
	int size;

	if (!ps || !ps->a || is_sorted_asc(ps->a))
		return ;
	size = stack_size(ps->a);
	if (size <= 1)
		return ;
	assign_indices(ps->a, size);
	bucket_push_to_b(ps, size);
	sort_three_a(ps);
	turk_insert_all_from_b(ps);
	align_min_to_top(ps);
}