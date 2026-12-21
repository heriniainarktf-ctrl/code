#include "codexion.h"

int	main(int ac, char **av)
{
	t_data	data;
	bool	ok;

	memset(&data, 0, sizeof(data));
	if (ac != 9 || !parse_args(&data, av))
	{
		fprintf(stderr, "Usage: %s number_of_coders time_to_burnout "
			"time_to_compile time_to_debug time_to_refactor "
			"number_of_compiles_required dongle_cooldown fifo|edf\n", av[0]);
		return (1);
	}
	if (!init_data(&data))
	{
		fprintf(stderr, "Error: initialization failed\n");
		return (1);
	}
	ok = run_simulation(&data);
	free_data(&data);
	if (!ok)
		return (1);
	return (0);
}
