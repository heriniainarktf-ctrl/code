#include "codexion.h"

long	get_time(void)
{
	struct timeval	tv;

	gettimeofday(&tv, NULL);
	return (tv.tv_sec * 1000 + tv.tv_usec / 1000);
}

void	log_status(t_coder *coder, char *message)
{
	pthread_mutex_lock(&coder->data->lock);
	if (!coder->data->stop)
		printf("%ld %d %s\n", get_time() - coder->data->start,
			coder->id, message);
	pthread_mutex_unlock(&coder->data->lock);
}

bool	is_stopped(t_data *data)
{
	bool	stop;

	pthread_mutex_lock(&data->lock);
	stop = data->stop;
	pthread_mutex_unlock(&data->lock);
	return (stop);
}

void	sim_sleep(t_data *data, long duration)
{
	long	end;

	end = get_time() + duration;
	while (get_time() < end && !is_stopped(data))
		usleep(500);
}
