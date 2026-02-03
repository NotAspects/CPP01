#include "Zombie.hpp"

int	main(void)
{
	Zombie*	horde;
	int		n;
	int		i;

	n = 5;
	horde = zombieHorde(n, "HordeZombie");
	for (i = 0; i < n; i++)
		horde[i].announce();
	delete[] horde;
	return (0);
}
