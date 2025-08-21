//GEMINI-pro DATASET v1.0 Category: Typing Speed Test ; Style: Ken Thompson
#include <stdio.h>
#include <time.h>
#include <stdlib.h>
#include <unistd.h>
#include <ctype.h>

#define MAX_WORDS 100
#define MAX_WORD_LENGTH 20

typedef struct {
	char word[MAX_WORD_LENGTH];
	int length;
} word_t;

int main(int argc, char** argv) {
	// Seed the random number generator
	srand(time(NULL));

	// Generate a list of 100 random words
	word_t words[MAX_WORDS];
	for (int i = 0; i < MAX_WORDS; i++) {
		// Generate a random word length between 1 and 20
		int length = rand() % MAX_WORD_LENGTH + 1;

		// Generate a random word
		for (int j = 0; j < length; j++) {
			words[i].word[j] = 'a' + (rand() % 26);
		}
		words[i].word[length] = '\0';
		words[i].length = length;
	}

	// Print the list of words to the screen
	for (int i = 0; i < MAX_WORDS; i++) {
		printf("%s\n", words[i].word);
	}

	// Start the timer
	time_t start_time = time(NULL);

	// Get the user's input
	char input[MAX_WORDS * MAX_WORD_LENGTH];
	fgets(input, sizeof(input), stdin);

	// Stop the timer
	time_t end_time = time(NULL);

	// Calculate the user's typing speed
	double typing_speed = (double) (strlen(input) - 1) / (end_time - start_time);

	// Print the user's typing speed to the screen
	printf("Your typing speed is: %.2f words per minute\n", typing_speed);

	return 0;
}