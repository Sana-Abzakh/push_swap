#include "push_swap.h"
#include "ft_printf/ft_printf.h"

t_stack *ft_create_node(int value)
{
    t_stack *node;

    node = malloc(sizeof(t_stack));
    if(!node)
        return(NULL);
    node->value = value;
    node->next = NULL;
    return(node);
}

t_stack	*ft_nodelast(t_stack *node)
{
	if (!node)
		return (NULL);
	while (node -> next != NULL)
	{
		node = node -> next;
	}
	return (node);
}

void	ft_add_node_back(t_stack **node, t_stack *new_node)
{
	if (!node || !new_node)
		return ;
	if (!*node)
	{
		*node = new_node;
	}
	else
	{
		ft_nodelast(*node)-> next = new_node;
	}
}

void	ft_add_node_front(t_stack **node, t_stack *new_node)
{
	if (!node || !new_node)
		return ;
	new_node->next = *node;
	*node = new_node;
}

void    ft_print_stack(t_stack *stack)
{
    t_stack *current;

    current = stack;
    while (current != NULL)
    {
        ft_printf("%i", current->content);
        current = current->next;
    }
	ft_printf("\n");
}

unsigned int	ft_lstsize(t_stack *stack)
{
	unsigned int	i;

	i = 0;
	while (stack != NULL)
	{
		i++;
		stack = stack -> next;
	}
	return (i);
}
