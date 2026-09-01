#include "bsq.h"

void	print_map(t_map *map)
{
	if (!map || !map->grid)
		return ;
	for (int i = 0; i < map->rows; i++)
		fprintf(stdout, "%s\n", map->grid[i]);
}

void	free_map(t_map *map)
{
	
}

int	main(int ac, char **av)
{

}