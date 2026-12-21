#include "codexion.h"

static void	queue_first_requests(t_data *data)
{
	long	i;

	data->start = get_time();
	i = 0;
	while (i < data->nb_coders)
		data->coders[i++].last_compile_start = data->start;
	i = 0;
	while (data->nb_coders > 1 && i < data->nb_coders)
	{
		request_dongles(&data->coders[i]);
		i += 2;
	}
	i = 1;
	while (i < data->nb_coders)
	{
		request_dongles(&data->coders[i]);
		i += 2;
	}
}

static long	create_coders(t_data *data)
{
	long	i;

	i = 0;
	while (i < data->nb_coders)
	{
		if (pthread_create(&data->coders[i].thread, NULL,
				coder_routine, &data->coders[i]) != 0)
			break ;
		i++;
	}
	return (i);
}

bool	run_simulation(t_data *data)
{
	long	created;
	bool	monitoring;

	pthread_mutex_lock(&data->lock);
	created = create_coders(data);
	monitoring = (created == data->nb_coders && pthread_create(&data->monitor,
				NULL, monitor_routine, data) == 0);
	data->stop = (!monitoring || data->compiles_required == 0);
	queue_first_requests(data);
	pthread_mutex_unlock(&data->lock);
	if (monitoring)
		pthread_join(data->monitor, NULL);
	else
		fprintf(stderr, "Error: thread creation failed\n");
	while (created > 0)
		pthread_join(data->coders[--created].thread, NULL);
	return (monitoring);
}
