#include "codexion.h"

void	request_dongles(t_coder *coder)
{
	t_request	request;

	request.coder = coder;
	request.ticket = coder->data->next_ticket++;
	request.key = request.ticket;
	if (coder->data->edf)
		request.key = coder->last_compile_start + coder->data->time_to_burnout;
	heap_push(&coder->left->queue, request);
	heap_push(&coder->right->queue, request);
}
