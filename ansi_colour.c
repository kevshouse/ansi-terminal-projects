#include <stdio.h>
#include <unistd.h>
#include <stdlib.h>
#include <time.h>
#include <signal.h> // For signal handling (Ctrl+C)

// Structure to hold a character and its position on the screen
typedef struct {
	char c;
	int row;
	int col;
} CharPos;

// This function will be called when the user presses Ctrl+C
void handle_exit(int sig)
{
	// Restore cursor visibility and reset text color before exiting
	printf("\033[?25h\033[0m\n");
	exit(0);
}

int main(void)
{
	// Set up the signal handler to catch Ctrl+C for a clean exit
	signal(SIGINT, handle_exit);

	// The text we want to display on the screen
	const char *text_block =
		"In olden times when wishing still helped one, there lived a king\n"
		"whose daughters were all beautiful, but the youngest was so beautiful\n"
		"that the sun itself, which has seen so much, was astonished whenever\n"
		"it shone in her face. Close by the king's castle lay a great dark\n"
		"forest, and under an old lime-tree in the forest was a well, and when\n"
		"the day was very warm, the king's child went out into the forest and\n"
		"sat down by the side of the cool fountain, and when she was bored\n"
		"she took a golden ball, and threw it up on high and caught it.";

	// Array of ANSI color codes for random selection
	const char *colors[] = {
		"\033[31m", "\033[32m", "\033[33m", "\033[34m", "\033[35m", "\033[36m", "\033[91m", "\033[92m", "\033[93m", "\033[94m", "\033[95m", "\033[96m"
	};
	int num_colors = sizeof(colors) / sizeof(colors[0]);

	// We'll store the positions of all non-whitespace characters here
	CharPos positions[2048];
	int char_count = 0;

	// --- Step 1: Clear screen, hide cursor, and draw the initial text ---

	// Hide cursor, clear screen, move to top-left (1,1)
	printf("\033[?25l\033[2J\033[H");

	int current_row = 1;
	int current_col = 1;
	const char *ptr = text_block;

	while (*ptr)
	{
		if (*ptr == '\n')
		{
			current_row++;
			current_col = 1;
			putchar('\n'); // Move to the next line
		}
		else
		{
			// If it's a printable character, store its position
			if (*ptr != ' ')
			{
				positions[char_count].c = *ptr;
				positions[char_count].row = current_row;
				positions[char_count].col = current_col;
				char_count++;
			}
			putchar(*ptr); // Print the character
			current_col++;
		}
		ptr++;
	}

	// --- Step 2: Start the animation loop ---

	srand(time(NULL)); // Seed the random number generator

	while (1)
	{
		if (char_count == 0) break; // No characters to animate

		// Pick a random character from our stored positions
		int rand_char_idx = rand() % char_count;
		// Pick a random color
		int rand_color_idx = rand() % num_colors;

		// Move the cursor to the character's position
		printf("\033[%d;%dH", positions[rand_char_idx].row, positions[rand_char_idx].col);

		// Print the character in the new random color
		printf("%s%c", colors[rand_color_idx], positions[rand_char_idx].c);

		// IMPORTANT: Flush the output buffer to force the terminal to draw the changes
		fflush(stdout);

		// Wait for a short period before changing the next character
		usleep(10000); // 10,000 microseconds = 10 milliseconds
	}

	handle_exit(0); // Clean up and exit if the loop ever finishes
	return 0;
}