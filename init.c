#include "codexion.h"

static void	init_coders(t_data *data)
{
	long	i;
	t_coder	*coder;

	i = 0;
	while (i < data->nb_coders)
	{
		coder = &data->coders[i];
		coder->id = i + 1;
		coder->data = data;
		coder->left = &data->dongles[i];
		coder->right = &data->dongles[(i + 1) % data->nb_coders];
		pthread_mutex_init(&data->dongles[i].lock, NULL);
		i++;
	}
}

bool	init_data(t_data *data)
{
	data->dongles = malloc(data->nb_coders * sizeof(t_dongle));
	data->coders = malloc(data->nb_coders * sizeof(t_coder));
	if (!data->dongles || !data->coders)
	{
		free(data->dongles);
		free(data->coders);
		return (false);
	}
	memset(data->dongles, 0, data->nb_coders * sizeof(t_dongle));
	memset(data->coders, 0, data->nb_coders * sizeof(t_coder));
	pthread_mutex_init(&data->lock, NULL);
	pthread_cond_init(&data->cond, NULL);
	init_coders(data);
	return (true);
}

void	free_data(t_data *data)
{
	long	i;

	i = 0;
	while (i < data->nb_coders)
		pthread_mutex_destroy(&data->dongles[i++].lock);
	pthread_mutex_destroy(&data->lock);
	pthread_cond_destroy(&data->cond);
	free(data->dongles);
	free(data->coders);
}
