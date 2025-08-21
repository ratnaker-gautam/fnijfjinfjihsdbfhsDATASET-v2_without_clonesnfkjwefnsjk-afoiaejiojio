//GEMINI-pro DATASET v1.0 Category: Typing Speed Test ; Style: grateful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_WORDS 100
#define MAX_WORD_LENGTH 50

int main() {
    // Seed the random number generator
    srand(time(NULL));

    // Generate a random list of words
    char words[MAX_WORDS][MAX_WORD_LENGTH];
    for (int i = 0; i < MAX_WORDS; i++) {
        for (int j = 0; j < MAX_WORD_LENGTH; j++) {
            words[i][j] = (rand() % 26) + 'a';
        }
        words[i][MAX_WORD_LENGTH - 1] = '\0';
    }

    // Print the list of words to the screen
    for (int i = 0; i < MAX_WORDS; i++) {
        printf("%s ", words[i]);
    }
    printf("\n");

    // Start the timer
    clock_t start = clock();

    // Get the user's input
    char input[MAX_WORDS * MAX_WORD_LENGTH];
    fgets(input, sizeof(input), stdin);

    // Stop the timer
    clock_t end = clock();

    // Calculate the user's typing speed
    int words_typed = 0;
    for (int i = 0; i < strlen(input); i++) {
        if (input[i] == ' ') {
            words_typed++;
        }
    }
    float time_elapsed = (float)(end - start) / CLOCKS_PER_SEC;
    float wpm = (words_typed / 5) / time_elapsed;

    // Print the user's typing speed to the screen
    printf("Your typing speed is %.2f WPM.\n", wpm);

    return 0;
}