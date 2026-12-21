#include "codexion.h"

static void	release_one(t_dongle *dongle, long cooldown)
{
	pthread_mutex_lock(&dongle->lock);
	dongle->held = false;
	dongle->available_at = 0;
	if (cooldown > 0)
		dongle->available_at = get_time() + cooldown + 1;
	pthread_mutex_unlock(&dongle->lock);
}

void	release_dongles(t_coder *coder)
{
	pthread_mutex_lock(&coder->data->lock);
	release_one(coder->left, coder->data->cooldown);
	release_one(coder->right, coder->data->cooldown);
	coder->compiles++;
	pthread_cond_broadcast(&coder->data->cond);
	pthread_mutex_unlock(&coder->data->lock);
}

static void	lone_coder(t_coder *coder)
{
	log_status(coder, "has taken a dongle");
	while (!is_stopped(coder->data))
		usleep(500);
}

void	*coder_routine(void *arg)
{
	t_coder	*coder;
	t_data	*data;

	coder = (t_coder *)arg;
	data = coder->data;
	if (data->nb_coders == 1)
		return (lone_coder(coder), NULL);
	while (take_dongles(coder))
	{
		sim_sleep(data, data->time_to_compile);
		release_dongles(coder);
		log_status(coder, "is debugging");
		sim_sleep(data, data->time_to_debug);
		log_status(coder, "is refactoring");
		sim_sleep(data, data->time_to_refactor);
		pthread_mutex_lock(&data->lock);
		request_dongles(coder);
		pthread_mutex_unlock(&data->lock);
	}
	return (NULL);
}
