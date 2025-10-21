#include <stdio.h>
#include <unistd.h>
#include <stdlib.h> // For rand(), srand()
#include <time.h>   // For time()

int main (int ac, char **av)
{
	if (ac == 2)
	{
		char	*pointer = av[1];
		int		i;
		char	*colors[] = {
			"\033[31m", // Red
			"\033[32m", // Green
			"\033[33m", // Yellow
			"\033[34m", // Blue
			"\033[35m", // Magenta
			"\033[36m"  // Cyan
		};
		int num_colors = sizeof(colors) / sizeof(colors[0]);

		srand(time(NULL)); // Seed random number generator

		while (*pointer)
		{
			i = 0;
			while (i < (pointer - av[1]))
			{
				write(1, " ", 1);
				i++;
			}
			// Apply random color
			write(1, colors[rand() % num_colors], 5); // 5 bytes for "\033[3Xm"
			write(1, pointer, 1);
			write(1, "\033[0m", 4); // Reset color
			write(1, "\n", 1);
			pointer++;
		}
	}
	else
		write(1, "\n", 1);
	return (0);
}
