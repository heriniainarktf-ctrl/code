#include "codexion.h"

/* Digits only (optional '+'), between 0 and INT_MAX */
static bool	parse_number(const char *str, long *result)
{
	long	number;

	number = 0;
	if (*str == '+')
		str++;
	if (*str == '\0')
		return (false);
	while (*str >= '0' && *str <= '9')
	{
		number = number * 10 + (*str - '0');
		if (number > INT_MAX)
			return (false);
		str++;
	}
	*result = number;
	return (*str == '\0');
}

bool	parse_args(t_data *data, char **av)
{
	if (!parse_number(av[1], &data->nb_coders)
		|| !parse_number(av[2], &data->time_to_burnout)
		|| !parse_number(av[3], &data->time_to_compile)
		|| !parse_number(av[4], &data->time_to_debug)
		|| !parse_number(av[5], &data->time_to_refactor)
		|| !parse_number(av[6], &data->compiles_required)
		|| !parse_number(av[7], &data->cooldown))
		return (false);
	data->edf = (strcmp(av[8], "edf") == 0);
	if (!data->edf && strcmp(av[8], "fifo") != 0)
		return (false);
	return (data->nb_coders > 0);
}
