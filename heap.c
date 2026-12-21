#include "codexion.h"

static bool	is_before(t_request a, t_request b)
{
	if (a.key != b.key)
		return (a.key < b.key);
	return (a.ticket < b.ticket);
}

static void	swap_requests(t_request *a, t_request *b)
{
	t_request	tmp;

	tmp = *a;
	*a = *b;
	*b = tmp;
}

void	heap_push(t_heap *heap, t_request request)
{
	int	i;

	i = heap->size++;
	heap->items[i] = request;
	while (i > 0 && is_before(heap->items[i], heap->items[(i - 1) / 2]))
	{
		swap_requests(&heap->items[i], &heap->items[(i - 1) / 2]);
		i = (i - 1) / 2;
	}
}

void	heap_pop(t_heap *heap)
{
	int	i;
	int	child;

	heap->items[0] = heap->items[--heap->size];
	i = 0;
	while (2 * i + 1 < heap->size)
	{
		child = 2 * i + 1;
		if (child + 1 < heap->size
			&& is_before(heap->items[child + 1], heap->items[child]))
			child++;
		if (!is_before(heap->items[child], heap->items[i]))
			return ;
		swap_requests(&heap->items[i], &heap->items[child]);
		i = child;
	}
}
