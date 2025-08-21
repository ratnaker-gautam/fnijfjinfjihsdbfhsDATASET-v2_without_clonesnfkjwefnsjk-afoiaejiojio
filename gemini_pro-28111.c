//GEMINI-pro DATASET v1.0 Category: Typing Speed Test ; Style: ephemeral
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_WORDS 100
#define MAX_WORD_LENGTH 20

int main() {
    // Seed the random number generator
    srand(time(NULL));

    // Generate a list of random words
    char words[NUM_WORDS][MAX_WORD_LENGTH];
    for (int i = 0; i < NUM_WORDS; i++) {
        // Generate a random word length
        int word_length = rand() % MAX_WORD_LENGTH + 1;

        // Generate a random word
        for (int j = 0; j < word_length; j++) {
            words[i][j] = 'a' + (rand() % 26);
        }

        // Terminate the word with a null character
        words[i][word_length] = '\0';
    }

    // Print the list of words
    printf("Type the following words as quickly and accurately as possible:\n");
    for (int i = 0; i < NUM_WORDS; i++) {
        printf("%s ", words[i]);
    }
    printf("\n\n");

    // Start the timer
    clock_t start_time = clock();

    // Get the user's input
    char input[NUM_WORDS * MAX_WORD_LENGTH];
    scanf("%s", input);

    // Stop the timer
    clock_t end_time = clock();

    // Calculate the elapsed time
    double elapsed_time = (double)(end_time - start_time) / CLOCKS_PER_SEC;

    // Calculate the typing speed
    double typing_speed = (double)NUM_WORDS / elapsed_time;

    // Print the typing speed
    printf("Your typing speed is %.2f words per minute.\n", typing_speed);

    return 0;
}