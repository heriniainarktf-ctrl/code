#include "codexion.h"

static bool	is_ready(t_dongle *dongle, t_coder *coder, long now)
{
	bool	ready;

	pthread_mutex_lock(&dongle->lock);
	ready = (!dongle->held && now >= dongle->available_at
			&& dongle->queue.size > 0
			&& dongle->queue.items[0].coder == coder);
	pthread_mutex_unlock(&dongle->lock);
	return (ready);
}

static long	cooldown_end(t_dongle *dongle)
{
	long	end;

	pthread_mutex_lock(&dongle->lock);
	end = dongle->available_at;
	pthread_mutex_unlock(&dongle->lock);
	return (end);
}

static void	wait_change(t_coder *coder)
{
	struct timespec	until;
	long			wake;

	wake = cooldown_end(coder->left);
	if (cooldown_end(coder->right) > wake)
		wake = cooldown_end(coder->right);
	if (wake <= get_time())
		pthread_cond_wait(&coder->data->cond, &coder->data->lock);
	else
	{
		until.tv_sec = wake / 1000;
		until.tv_nsec = (wake % 1000) * 1000000;
		pthread_cond_timedwait(&coder->data->cond, &coder->data->lock, &until);
	}
}

static void	grab(t_dongle *dongle, t_coder *coder)
{
	pthread_mutex_lock(&dongle->lock);
	dongle->held = true;
	heap_pop(&dongle->queue);
	pthread_mutex_unlock(&dongle->lock);
	printf("%ld %d has taken a dongle\n",
		get_time() - coder->data->start, coder->id);
}

bool	take_dongles(t_coder *coder)
{
	t_data	*data;
	long	now;

	data = coder->data;
	pthread_mutex_lock(&data->lock);
	now = get_time();
	while (!data->stop && (!is_ready(coder->left, coder, now)
			|| !is_ready(coder->right, coder, now)
			|| now - coder->last_compile_start >= data->time_to_burnout))
	{
		wait_change(coder);
		now = get_time();
	}
	if (data->stop)
	{
		pthread_mutex_unlock(&data->lock);
		return (false);
	}
	grab(coder->left, coder);
	grab(coder->right, coder);
	coder->last_compile_start = now;
	printf("%ld %d is compiling\n", now - data->start, coder->id);
	pthread_mutex_unlock(&data->lock);
	return (true);
}
