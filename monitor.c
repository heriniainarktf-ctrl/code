#include "codexion.h"

static bool	all_done(t_data *data)
{
	long	i;

	i = 0;
	while (i < data->nb_coders)
	{
		if (data->coders[i].compiles < data->compiles_required)
			return (false);
		i++;
	}
	return (true);
}

static void	check_burnout(t_data *data)
{
	long	i;
	long	now;

	now = get_time();
	i = 0;
	while (i < data->nb_coders && !data->stop)
	{
		if (now - data->coders[i].last_compile_start >= data->time_to_burnout)
		{
			printf("%ld %d burned out\n", now - data->start,
				data->coders[i].id);
			data->stop = true;
		}
		i++;
	}
}

void	*monitor_routine(void *arg)
{
	t_data	*data;

	data = (t_data *)arg;
	pthread_mutex_lock(&data->lock);
	while (!data->stop)
	{
		if (all_done(data))
			data->stop = true;
		else
			check_burnout(data);
		if (data->stop)
			break ;
		pthread_mutex_unlock(&data->lock);
		usleep(500);
		pthread_mutex_lock(&data->lock);
	}
	pthread_cond_broadcast(&data->cond);
	pthread_mutex_unlock(&data->lock);
	return (NULL);
}
