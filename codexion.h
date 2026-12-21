#ifndef CODEXION_H
# define CODEXION_H

# include <limits.h>
# include <pthread.h>
# include <stdbool.h>
# include <stdio.h>
# include <stdlib.h>
# include <string.h>
# include <sys/time.h>
# include <unistd.h>

typedef struct s_data	t_data;
typedef struct s_coder	t_coder;

typedef struct s_request
{
	long	key;
	long	ticket;
	t_coder	*coder;
}	t_request;

typedef struct s_heap
{
	t_request	items[2];
	int			size;
}	t_heap;

typedef struct s_dongle
{
	pthread_mutex_t	lock;
	bool			held;
	long			available_at;
	t_heap			queue;
}	t_dongle;

struct s_coder
{
	int			id;
	long		compiles;
	long		last_compile_start;
	t_dongle	*left;
	t_dongle	*right;
	pthread_t	thread;
	t_data		*data;
};

struct s_data
{
	long			nb_coders;
	long			time_to_burnout;
	long			time_to_compile;
	long			time_to_debug;
	long			time_to_refactor;
	long			compiles_required;
	long			cooldown;
	bool			edf;
	bool			stop;
	long			start;
	long			next_ticket;
	pthread_t		monitor;
	pthread_mutex_t	lock;
	pthread_cond_t	cond;
	t_dongle		*dongles;
	t_coder			*coders;
};

bool	parse_args(t_data *data, char **av);
bool	init_data(t_data *data);
void	free_data(t_data *data);
void	heap_push(t_heap *heap, t_request request);
void	heap_pop(t_heap *heap);
void	request_dongles(t_coder *coder);
bool	take_dongles(t_coder *coder);
void	release_dongles(t_coder *coder);
void	*coder_routine(void *arg);
void	*monitor_routine(void *arg);
bool	run_simulation(t_data *data);
long	get_time(void);
void	log_status(t_coder *coder, char *message);
bool	is_stopped(t_data *data);
void	sim_sleep(t_data *data, long duration);

#endif
